using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Entities;
using SQLite;

namespace _253502_Chertok_lab1.Services
{
    public class SQLiteService : IDbService
    {
        SQLiteConnection db = new SQLiteConnection(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"database.db"));

        public IEnumerable<Brigada> GetAllBrigades()
        {
            return db.Table<Brigada>();
        }
        public IEnumerable<Work> GetWorks(int id)
        {
            return db.Query<Work>("SELECT * FROM works WHERE Works.BrigadaId = ?", id);
        }
        public void Init()
        {
            db.DropTable<Brigada>();
            db.DropTable<Work>();

            db.CreateTable<Brigada>();
            db.CreateTable<Work>();

            db.Insert(new Brigada("FirstBrigada", 30));
            db.Insert(new Brigada("SecondBrigada", 50));
            db.Insert(new Brigada("ThirdBrigada", 10));


            db.Insert(new Work("SomeWork1", "bad", 1, 10));
            db.Insert(new Work("SomeWork2", "good", 1, 100));
            db.Insert(new Work("SomeWork3", "neutral", 1, 23));
            db.Insert(new Work("SomeWork4", "bad", 2, 50));
            db.Insert(new Work("SomeWork5", "normal", 2, 20));
            db.Insert(new Work("SomeWork6", "bad", 2, 55));
            db.Insert(new Work("SomeWork7", "normal", 3, 25));
            db.Insert(new Work("SomeWork8", "normal", 3, 25));
            db.Insert(new Work("SomeWork9", "normal", 3, 25));
        }
    }
}
