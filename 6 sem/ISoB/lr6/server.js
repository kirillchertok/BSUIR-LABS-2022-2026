const express = require('express');
const bodyParser = require('body-parser');
const sqlite3 = require('sqlite3').verbose();
const readline = require('readline');

const app = express();
app.use(bodyParser.json());

const db = new sqlite3.Database(':memory:', sqlite3.OPEN_READWRITE | sqlite3.OPEN_CREATE, (err) => {
  if (err) console.error(err.message);
});

db.serialize(() => {
  db.run("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT, password TEXT)");
  db.run("INSERT INTO users (username, password) VALUES ('admin', 'secret123')");
});

let protectionEnabled = false;

function dangerouslyExec(sql) {
  return new Promise((resolve, reject) => {
    const queries = sql.split(';').filter(q => q.trim().length > 0);
    
    const executeNext = (index) => {
      if (index >= queries.length) return resolve({ success: true });
      
      db.run(queries[index].trim(), function(err) {
        if (err) return reject(err);
        executeNext(index + 1);
      });
    };
    
    executeNext(0);
  });
}

app.post('/register-unsafe', async (req, res) => {
  const { username, password } = req.body;
  
  const query = `INSERT INTO users (username, password) VALUES ('${username}', '${password}')`;
  
  console.log(`Выполняется небезопасный запрос: ${query}`);
  
  try {
    const result = await dangerouslyExec(query);
    res.json(result);
  } catch (err) {
    console.error('Ошибка:', err.message);
    res.status(500).json({ 
      error: "Ошибка при регистрации", 
      details: err.message,
      vulnerable: "Сервер УЯЗВИМ к SQL-инъекциям!" 
    });
  }
});

app.post('/register-safe', (req, res) => {
  const { username, password } = req.body;
  
  const query = "INSERT INTO users (username, password) VALUES (?, ?)";
  console.log(`Выполняется безопасный запрос: ${query} с параметрами [${username}, ${password}]`);
  
  db.run(query, [username, password], function(err) {
    if (err) {
      return res.status(500).json({ error: "Ошибка при регистрации" });
    }
    res.json({ success: true, id: this.lastID });
  });
});

app.get('/users', (req, res) => {
  db.all("SELECT id, username FROM users", [], (err, rows) => {
    if (err) {
      return res.status(500).json({ error: "Ошибка базы данных" });
    }
    res.json(rows);
  });
});

app.get('/check-db', (req, res) => {
  db.all("SELECT * FROM sqlite_master WHERE type='table'", [], (err, tables) => {
    if (err) {
      return res.status(500).json({ error: "База данных повреждена", details: err.message });
    }
    res.json({ tables });
  });
});

const PORT = 3000;
const server = app.listen(PORT, () => {
  console.log(`Сервер запущен на порту ${PORT}`);
  
  const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
  });

  function showMenu() {
    console.log(`\nТекущий режим защиты: ${protectionEnabled ? 'ВКЛЮЧЕН (безопасный)' : 'ВЫКЛЮЧЕН (уязвимый)'}`);
    console.log(`1. Зарегистрировать пользователя (тест инъекции)`);
    console.log(`2. Проверить состояние базы данных`);
    console.log(`3. Переключить защиту (сейчас ${protectionEnabled ? 'вкл' : 'выкл'})`);
    console.log(`4. Посмотреть всех пользователей`);
    console.log(`5. Выйти`);
    
    rl.question('Выберите действие: ', async (choice) => {
      switch (choice) {
        case '1':
          rl.question('Введите логин: ', (username) => {
            rl.question('Введите пароль: ', async (password) => {
              try {
                const endpoint = protectionEnabled ? '/register-safe' : '/register-unsafe';
                const response = await fetch(`http://localhost:${PORT}${endpoint}`, {
                  method: 'POST',
                  headers: { 'Content-Type': 'application/json' },
                  body: JSON.stringify({ username, password })
                });
                const data = await response.json();
                if (data.error) {
                  console.log(`Ошибка: ${data.error}`);
                  if (data.vulnerable) console.log(data.vulnerable);
                } else {
                  console.log(`Успех! ID нового пользователя: ${data.id}`);
                }
              } catch (err) {
                console.log('Фатальная ошибка:', err.message);
              }
            
              showMenu();
            });
          });
          break;
          
        case '2':
          try {
            const response = await fetch(`http://localhost:${PORT}/check-db`);
            const dbState = await response.json();
            if (dbState.error) {
              console.log('БАЗА ДАННЫХ ПОВРЕЖДЕНА!');
            } else {
              console.log('Текущие таблицы:', dbState.tables);
            }
          } catch (err) {
            console.log('Ошибка:', err.message);
          }
          showMenu();
          break;
          
        case '3':
          protectionEnabled = !protectionEnabled;
          console.log(`Защита теперь ${protectionEnabled ? 'включена' : 'выключена'}`);
          showMenu();
          break;
          
        case '4':
          try {
            const response = await fetch(`http://localhost:${PORT}/users`);
            const users = await response.json();
            console.log('Список пользователей:');
            console.log(users);
          } catch (err) {
            console.log('Ошибка:', err.message);
          }
          showMenu();
          break;

        case '5':
          rl.close();
          server.close();
          break;
          
        default:
          console.log('Неверный выбор');
          showMenu();
      }
    });
  }

  console.log('\nПопробуйте эти инъекции при выключенной защите:');
  console.log('1. Удаление таблицы: \', \'\'); DROP TABLE users --');
  console.log('2. Создание нового пользователя: \', \'\'); INSERT INTO users (username, password) VALUES (\'hacker\', \'pwned\') --');
  
  showMenu();
});