using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _253502_Chertok_lab4
{
    internal class FileS : IFileService<Student> 
    {
        public IEnumerable<Student> ReadFile(string fileName)
        {
            if(!File.Exists(fileName))
            {
                throw new FileNotFoundException();
            }
            using (var stream = File.OpenRead(fileName))
            {
                using (BinaryReader binaryReader = new BinaryReader(stream) )
                {
                    while(stream.Position < stream.Length)
                    {
                        int age;
                        string name;
                        bool otchislen;
                        try
                        {
                            name = binaryReader.ReadString();
                            age = binaryReader.ReadInt32();
                            otchislen = binaryReader.ReadBoolean();
                        }
                        catch (Exception ex)
                        {
                            Console.WriteLine(ex.Message);
                            Console.WriteLine("Ошибка в RF");
                            yield break;
                        }
                        yield return new Student(age, name, otchislen);
                    }
                }
            }
        }
        public void SaveData(IEnumerable<Student> data, string fileName)
        {
            if(File.Exists(fileName))
            {
                try
                {
                    File.Delete(fileName);
                }
                catch(Exception ex)
                {
                    Console.WriteLine(ex.Message);
                    return;
                }
            }
            using (var stream = File.Open(fileName,FileMode.OpenOrCreate))
            {
                using (BinaryWriter binaryWriter = new BinaryWriter(stream))
                {
                    foreach (var student in data)
                    {
                        try
                        {
                            binaryWriter.Write(student.Name);
                            binaryWriter.Write(student.Age);
                            binaryWriter.Write(student.OTchislen);
                        }
                        catch(Exception ex)
                        {
                            Console.WriteLine(ex.Message);
                            Console.WriteLine("Ошибка в SD");
                            break;
                        }
                    }
                }
            }
        }
    }
}
