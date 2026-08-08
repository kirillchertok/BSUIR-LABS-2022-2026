using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab4
{
    internal class MyCustomComparer: IComparer<Student>
    {
        public int Compare(Student? student1, Student? student2)
        {
            return string.Compare(student1?.Name,student2?.Name);
        }
    }
}
