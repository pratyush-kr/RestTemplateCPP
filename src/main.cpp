#include <iostream>
#include "RestTemplate.h"

int main() {
    std::cout << "Hello World" << std::endl;
    RestTemplate<std::string, std::string> restTemplate;
    std::string curl_useragent = "CythonRestClient/1.0";
    restTemplate.addOption(CURLOPT_USERAGENT, curl_useragent.c_str());
    restTemplate.get("https://google.com/", "");
    return 0;
}