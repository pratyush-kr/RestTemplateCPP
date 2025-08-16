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
void RestTemplate<RequestType, ResponseType>::addOption(CURLoption option,
                                                        const std::string& value) {
    options[option] = value;
    curl_easy_setopt(curl, option, value.c_str());
}

// Implement get, post, put, deleteRequest similarly
template <typename RequestType, typename ResponseType>
ResponseType
RestTemplate<RequestType, ResponseType>::get(const std::string& url, const RequestType& request,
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