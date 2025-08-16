#pragma once
#include <string>
#include <map>
#include <curl/curl.h>

template <typename RequestType, typename ResponseType> class RestTemplate {
  private:
    CURL* curl;
    std::map<CURLoption, std::string> options;

  public:
    RestTemplate(const std::map<CURLoption, std::string>& opts);
    ~RestTemplate();

    void addOption(CURLoption option, const std::string& value);

    ResponseType get(const std::string& url, const RequestType& request);
    ResponseType post(const std::string& url, const RequestType& request);
    ResponseType put(const std::string& url, const RequestType& request);
    ResponseType deleteRequest(const std::string& url, const RequestType& request);
};

#include "RestTemplate.tpp"