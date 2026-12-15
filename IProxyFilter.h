//
// Created by tvysh on 12/13/26.
//

#ifndef PROXYYOUTUBESERVER_IPROXYFILTER_H
#define PROXYYOUTUBESERVER_IPROXYFILTER_H

#include <boost/beast/http.hpp>

namespace http = boost::beast::http;

enum class FilterVerdict {
    Allow,
    Deny,
    Modified
};

class IProxyFilter {
public:
    virtual FilterVerdict onRequest(http::request<http::string_body>& request) {
        return FilterVerdict::Allow;
    };

    virtual FilterVerdict onResponse(http::response<http::string_body>& response) {
        return FilterVerdict::Allow;
    };

    virtual FilterVerdict onSni(std::string_view domen) {
        return FilterVerdict::Allow;
    }

    virtual ~IProxyFilter() = default;

};

#endif //PROXYYOUTUBESERVER_IPROXYFILTER_H
