using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Lab5.Domain;
using System.Xml.Linq;
using System.Xml.Serialization;
using System.Text.Json;

namespace SerializerLib
{
    public class Serializer : ISerializer
    {
        public IEnumerable<Planet> DeSerializeByLINQ(string fileName)
        {
            if (!File.Exists(fileName))
            {
                throw new Exception();
            }
            XDocument xDocument = XDocument.Load(fileName);
            return (from planet in xDocument.Descendants("planet")
                    select new Planet(
                        (string)planet.Element("name"),
                        (int)planet.Element("volue"),
                        (from sputnik in planet.Descendants("sputnik")
                        select new Sputnik(
                            (string)sputnik.Element("name"),
                            (int)sputnik.Element("distance")
                        )).ToList() 
                        ));
        }
        public IEnumerable<Planet> DeSerializeXML(string fileName)
        {
            XmlSerializer xmlSerializer = new XmlSerializer(typeof(List<Planet>));
            using (FileStream fs = new FileStream(fileName,FileMode.OpenOrCreate))
            {
                return xmlSerializer.Deserialize(fs) as IEnumerable<Planet>;
            }
        }
        public IEnumerable<Planet> DeSerializeJSON(string fileName)
        {
            string json = File.ReadAllText(fileName);
            var list = JsonSerializer.Deserialize<List<Planet>>(json);
            foreach (var item in list)
            {
                yield return item;
            }
        }
        public void SerializeByLINQ(IEnumerable<Planet> list, string fileName)
        {
            XDocument xDoc = new XDocument();
            XElement xelem = new XElement("planets");
            foreach(var planet in list)
            {
                XElement xplanet = new XElement("planet");
                xplanet.Add(new XElement("name",planet.Name));
                xplanet.Add(new XElement("volue", planet.Volue));
                XElement xsputniks = new XElement("sputinks");
                foreach(var sputnik in planet.Sputniks)
                {
                    XElement xsputnik = new XElement("sputnik");
                    xsputnik.Add(new XElement("name", sputnik.Name));
                    xsputnik.Add(new XElement("distance", sputnik.Distance));
                    xsputniks.Add(xsputnik);
                }
                xplanet.Add(xsputniks);
                xelem.Add(xplanet);
            }
            xDoc.Add(xelem);
            xDoc.Save(fileName);
        }
        public void SerializeXML(IEnumerable<Planet> list, string fileName)
        {
            XmlSerializer xmlSerializer = new XmlSerializer(typeof(List<Planet>));
            using (FileStream fs = new FileStream(fileName,FileMode.OpenOrCreate))
            {
                xmlSerializer.Serialize(fs, list);
            }
        }
        public void SerializeJSON(IEnumerable<Planet> list, string fileName)
        {
            string jsonString = JsonSerializer.Serialize(list);
            File.WriteAllText(fileName, jsonString);
        }
    }
}
