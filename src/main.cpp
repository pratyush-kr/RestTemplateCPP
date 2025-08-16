#include <iostream>
#include "RestTemplate.h"

int main() {
    std::cout << "Hello World" << std::endl;
    RestTemplate<std::string, std::string> restTemplate;
    restTemplate.post("https://abc.com/");
    return 0;
}