#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "RestTemplate.tpp" // Ensure this includes the full template definition

namespace py = pybind11;

template <typename RequestType, typename ResponseType>
void declare_rest_template(py::module_& m, const std::string& name) {
    py::class_<RestTemplate<RequestType, ResponseType>>(m, name.c_str(), R"doc(
RestTemplate class for making HTTP requests.

Parameters:
    None

Methods:
    get(url, request, headers) -> str
        Perform a GET request with optional request body and headers.
)doc")
        .def(py::init<>(), R"doc(
                Constructs a new RestTemplate instance.
                This object can be used to perform HTTP requests using the `get` method.
                No parameters are required for initialization.
            )doc")
        .def(
            "get",
            [](RestTemplate<RequestType, ResponseType>& self, const std::string& url = "",
               const RequestType& request = RequestType(),
               const std::map<std::string, std::string>& headers = {}) {
                return self.get(url, request, headers);
            },
            py::arg("url"), py::arg("request"), py::arg("headers"));
}

// Explicit instantiation for desired types
PYBIND11_MODULE(RestTemplate, m) {
    m.doc() = "CythonRest Python bindings";
    declare_rest_template<std::string, std::string>(m, "RestTemplate");
}
