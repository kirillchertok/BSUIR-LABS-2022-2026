import io.ktor.client.*
import io.ktor.client.request.*
import io.ktor.client.statement.*
import io.ktor.http.contentType
import kotlinx.serialization.*
import kotlinx.serialization.json.Json

@Serializable
data class ExchangeRatesResponse(
    val rates: Map<String, Double>
)

class ExchangeRatesService {
    private val client = HttpClient()

    suspend fun fetchExchangeRates(baseCurrency: String): ExchangeRatesResponse? {
        return try {
            val response: String = client.get("https://api.exchangerate-api.com/v4/latest/$baseCurrency") {
                contentType(io.ktor.http.ContentType.Application.Json)
            }.bodyAsText()

            val json = Json { ignoreUnknownKeys = true }

            json.decodeFromString(response)
        } catch (e: Exception) {
            println("Error fetching rates: ${e.message}")
            null
        }
    }

    fun closeClient() {
        client.close()
    }
}
