using _253502_Chertok_lab1.Entities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace _253502_Chertok_lab1.Services
{
    public class RateService : IRateService
    {
        public HttpClient httpClient;

        public RateService(HttpClient httpClient)
        {
            this.httpClient = httpClient;
        }

        public async ValueTask<IEnumerable<Rate>?> GetRates(DateTime date)
        {
            IEnumerable<Rate>? result = new List<Rate>();

            Uri uri = new Uri("https://www.nbrb.by/api/exrates/rates" + "?ondate=" + date.ToString("yyyy-MM-dd") + "&periodicity=0");

            HttpResponseMessage response = await httpClient.GetAsync(uri);

            if (response.IsSuccessStatusCode)
            {
                string content = response.Content.ReadAsStringAsync().Result;
                result = JsonSerializer.Deserialize<IEnumerable<Rate>>(content);
            }

            return result;
        }
    }
}
