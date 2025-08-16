#pragma once
#include <string>
#include <map>
#include <curl/curl.h>

template <typename RequestType, typename ResponseType> class RestTemplate {
  private:
    CURL* curl;
    std::map<CURLoption, std::string> options;

  public:
    RestTemplate(std::map<CURLoption, std::string> opts = {}) : options(std::move(opts)) {
        curl = curl_easy_init();
        // Apply options here if needed
    }

    ~RestTemplate() {
        if (curl)
            curl_easy_cleanup(curl);
    }

    void addOption(CURLoption option, const std::string& value) {
        options[option] = value;
        curl_easy_setopt(curl, option, value.c_str());
    }

    ResponseType get(const std::string& url, const RequestType& request);
    ResponseType post(const std::string& url, const RequestType& request);
    ResponseType put(const std::string& url, const RequestType& request);
    ResponseType deleteRequest(const std::string& url, const RequestType& request);
};

#include "RestTemplate.tpp"