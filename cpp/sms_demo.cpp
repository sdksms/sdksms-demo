// C++ Example (Requires libcurl and openssl)
#include <iostream>
#include <string>
#include <curl/curl.h> 
#include <openssl/md5.h>
#include <iomanip>
#include <sstream>

// Simple MD5 wrapper
std::string md5(const std::string& str) {
    unsigned char hash[MD5_DIGEST_LENGTH];
    MD5((unsigned char*)str.c_str(), str.size(), hash);
    std::stringstream ss;
    for(int i = 0; i < MD5_DIGEST_LENGTH; i++)
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    return ss.str();
}

int main() {
    std::string userName = "lsgy";
    std::string password = "VWjFR";
    long long timestamp = 1672531200000; // Use actual timestamp
    
    std::string sign = md5(userName + std::to_string(timestamp) + md5(password));

    // Manual JSON construction
    std::string json = "{"
        "\"userName\": \"" + userName + "\","
        "\"timestamp\": " + std::to_string(timestamp) + ","
        "\"sign\": \"" + sign + "\","
        "\"messageList\": ["
            "{\"phone\": \"15011111111\", \"content\": \"[Signature] SMS Content 1\"},"
            "{\"phone\": \"15022222222\", \"content\": \"[Signature] SMS Content 2\"}"
        "]"
    "}";

    CURL* curl = curl_easy_init();
    if(curl) {
        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json;charset=utf-8");
        
        curl_easy_setopt(curl, CURLOPT_URL, "https://sdksms.com/api/sendMessageOne");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json.c_str());
        
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return 0;
}
