using System;
using System.Net.Http;
using System.Text;
using System.Security.Cryptography;
using System.Threading.Tasks;

class SmsDemo
{
    static async Task Main(string[] args)
    {
        string userName = "lsgy";
        string password = "VWjFR";
        long timestamp = DateTimeOffset.Now.ToUnixTimeMilliseconds();

        // Calculate Sign
        string sign = CalculateMD5(userName + timestamp + CalculateMD5(password));

        string json = $@"{{
            ""userName"": ""{userName}"",
            ""timestamp"": {timestamp},
            ""sign"": ""{sign}"",
            ""messageList"": [
                {{ ""phone"": ""15011111111"", ""content"": ""[Signature] SMS Content 1"" }},
                {{ ""phone"": ""15022222222"", ""content"": ""[Signature] SMS Content 2"" }}
            ]
        }}";

        using (var client = new HttpClient())
        {
            var content = new StringContent(json, Encoding.UTF8, "application/json");
            var response = await client.PostAsync("https://sdksms.com/api/sendMessageOne", content);
            string result = await response.Content.ReadAsStringAsync();
            Console.WriteLine(result);
        }
    }

    static string CalculateMD5(string input)
    {
        using (MD5 md5 = MD5.Create())
        {
            byte[] inputBytes = Encoding.UTF8.GetBytes(input);
            byte[] hashBytes = md5.ComputeHash(inputBytes);
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < hashBytes.Length; i++)
            {
                sb.Append(hashBytes[i].ToString("x2"));
            }
            return sb.ToString();
        }
    }
}
