using System;
using System.Collections.Generic;
using System.ComponentModel.DataAnnotations;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab1.Entities
{
    public class Rate
    {
        [Key]
        public int Cur_ID { get; set; }
        public DateTime Date { get; set; }
        public string Cur_Abbreviation { get; set; } = string.Empty;
        public int Cur_Scale { get; set; }
        public string Cur_Name { get; set; } = string.Empty;
        public decimal? Cur_OfficialRate { get; set; }
    }
}
