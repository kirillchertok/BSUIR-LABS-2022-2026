-module(program).  % Определение модуля с именем 'program'.
-export([start/0]).  % Экспорт функции 'start', без параметров.

start() ->  % Определение функции 'start'.
    Name = "Erlang",  % Объявление строковой переменной Name.
    Numbers = [1, 2, 3, 4, 5],  % Создание списка чисел.
    Length = 5,  % Длина списка Numbers.
    Sum = 15,  % Сумма элементов списка.

    io:format("Name: ~p~n", [Name]),  % Вывод строки Name.
    io:format("Numbers: ~p, Length: ~p, Sum: ~p~n", [Numbers, Length, Sum]),  % Вывод списка, длины и суммы.

    First = 1,  % Получение числа 1.
    Result = case First of  % Проверка значения.
        1 -> "First number is one";  % Если равно 1 — сообщение.
        2 -> "First number is two"  % Если равно 1 — сообщение.
    end,

    io:format("Check: ~p~n", [Result]),  % Вывод результата проверки.

    Flag = true,  % Объявление логической переменной.
    if
        Flag -> io:format("Flag is true~n");  % Если Flag истинен — выводим сообщение.
        true -> io:format("Flag is false~n")  % Иначе — альтернативное сообщение.
    end.
