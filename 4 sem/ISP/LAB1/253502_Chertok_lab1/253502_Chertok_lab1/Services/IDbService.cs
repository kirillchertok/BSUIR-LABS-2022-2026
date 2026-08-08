using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using _253502_Chertok_lab1.Entities;

namespace _253502_Chertok_lab1.Services
{
    public interface IDbService
    {
        public IEnumerable<Brigada> GetAllBrigades();
        public IEnumerable<Work> GetWorks(int id);
        public void Init();
    }
}
