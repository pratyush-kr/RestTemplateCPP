#pragma once
#include "RestTemplate.h"

static size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    std::string* mem = static_cast<std::string*>(userp);
    mem->append(static_cast<char*>(contents), realsize);
    return realsize;
}

template <typename RequestType, typename ResponseType>
RestTemplate<RequestType, ResponseType>::RestTemplate(const std::map<CURLoption, std::string>& opts)
    : options(opts) {
    curl = curl_easy_init();
}

template <typename RequestType, typename ResponseType>
RestTemplate<RequestType, ResponseType>::~RestTemplate() {
    if (curl) {
        curl_easy_cleanup(curl);
    } else {
        std::cerr << "CURL handle is not initialized, cannot clean up." << std::endl;
        // throw std::runtime_error("CURL handle is not initialized, unable to clean");
    }
}

template <typename RequestType, typename ResponseType>
RestTemplate<RequestType, ResponseType>::RestTemplate() {
    curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("Failed to initialize CURL");
    }
    options = {};
}

template <typename RequestType, typename ResponseType>
void RestTemplate<RequestType, ResponseType>::addOption(CURLoption option, const auto& value) {
    try {
        options[option] = value;
        curl_easy_setopt(curl, option, value);
    } catch (const std::exception& e) {
        std::cerr << "Error adding CURL option: " << e.what() << std::endl;
        throw std::runtime_error("Failed to add CURL option");
    }
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::get(const std::string& url, const RequestType& request,
                                             const std::map<std::string, std::string>& headers) {
    if (!curl) {
        throw std::runtime_error("CURL handle is not initialized");
    }

    // Set URL and HTTP GET
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);

    // Apply stored options
    for (const auto& [opt, val] : options) {
        curl_easy_setopt(curl, opt, val.c_str());
    }

    // Set headers
    struct curl_slist* curl_headers = nullptr;
    for (const auto& [key, value] : headers) {
        std::string header = key + ": " + value;
        curl_headers = curl_slist_append(curl_headers, header.c_str());
    }
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, curl_headers);

    // Response buffer
    std::string response_data;
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        curl_slist_free_all(curl_headers);
        throw std::runtime_error("CURL GET request failed: " +
                                 std::string(curl_easy_strerror(res)));
    }

    // Clean up headers
    curl_slist_free_all(curl_headers);
    // std::cout << "Response: " << response_data << std::endl;
    // Convert response_data to ResponseType
    if constexpr (std::is_same<ResponseType, std::string>::value) {
        return response_data;
    } else {
        // You can specialize this for JSON parsing, etc.
        return ResponseType(response_data);
    }
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::post(const std::string& url, const RequestType& request,
                                              const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a POST request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request.c_str());
    std::cout << "sending request: " << request << " to " << url << std::endl;

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::put(const std::string& url, const RequestType& request,
                                             const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a PUT request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PUT");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request.c_str());

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType RestTemplate<RequestType, ResponseType>::deleteRequest(
    const std::string& url, const RequestType& request,
    const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a DELETE request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request.c_str());

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::get(const std::string& url,
                                             const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a GET request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::post(const std::string& url,
                                              const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a POST request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    std::cout << "sending request to " << url << std::endl;

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::put(const std::string& url,
                                             const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a PUT request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PUT");

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}

template <typename RequestType, typename ResponseType>
ResponseType RestTemplate<RequestType, ResponseType>::deleteRequest(
    const std::string& url, const std::map<std::string, std::string>& headers) {
    // Set up the CURL easy handle for a DELETE request
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");

    // Perform the request and handle the response
    // ...

    return ResponseType(); // Return the appropriate response
}
