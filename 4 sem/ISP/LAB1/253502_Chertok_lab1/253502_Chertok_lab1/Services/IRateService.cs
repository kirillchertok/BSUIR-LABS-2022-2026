using _253502_Chertok_lab1.Entities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab1.Services
{
    public interface IRateService
    {
        ValueTask<IEnumerable<Rate>?> GetRates(DateTime date);
    }
}
