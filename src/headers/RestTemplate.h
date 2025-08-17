#pragma once
#include <string>
#include <map>
#include <curl/curl.h>
#include <iostream>

template <typename RequestType, typename ResponseType> class RestTemplate {
  private:
    CURL* curl;
    std::map<CURLoption, std::string> options;

  public:
    RestTemplate(const std::map<CURLoption, std::string>& opts);
    RestTemplate();
    ~RestTemplate();

    void addOption(CURLoption option, const auto& value);

    ResponseType get(const std::string& url, const RequestType& request,
                     const std::map<std::string, std::string>& headers = {});
    ResponseType post(const std::string& url, const RequestType&,
                      const std::map<std::string, std::string>& headers = {});
    ResponseType put(const std::string& url, const RequestType& request,
                     const std::map<std::string, std::string>& headers = {});
    ResponseType deleteRequest(const std::string& url, const RequestType& request,
                               const std::map<std::string, std::string>& headers = {});
    ResponseType get(const std::string& url,
                     const std::map<std::string, std::string>& headers = {});
    ResponseType post(const std::string& url,
                      const std::map<std::string, std::string>& headers = {});
    ResponseType put(const std::string& url,
                     const std::map<std::string, std::string>& headers = {});
    ResponseType deleteRequest(const std::string& url,
                               const std::map<std::string, std::string>& headers = {});
};

#include "RestTemplate.tpp"