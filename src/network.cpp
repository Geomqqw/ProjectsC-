#include "network.h"
#include <curl/curl.h>

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{


	size_t totalSize = size * nmemb;
	std::string* buffer = static_cast<std::string*>(userp);
	buffer->append(static_cast<char*>(contents), totalSize);
	return totalSize;
}

std::string HttpGet(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string response;
    if (!curl) return response;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "CryptoTracker/1.0");

    // Если упрёшься в лимит публичного API, зарегистрируй Demo-ключ
    // на coingecko.com и раскомментируй:
    // struct curl_slist* headers = nullptr;
    // headers = curl_slist_append(headers, "x-cg-demo-api-key: TVOJ_KLYUCH");
    // curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    CURLcode res = curl_easy_perform(curl);
    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    if (res != CURLE_OK || httpCode != 200) {
        response.clear(); // ошибка сети или сервер вернул не 200 OK
    }

    curl_easy_cleanup(curl);
    return response;
}
