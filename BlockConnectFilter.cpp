//
// Created by tvysh on 12/13/26.
//

#include "BlockConnectFilter.h"

bool BlockConnectFilter::findDomainAndItsParentToo(std::string_view domain) {
    while (!domain.empty()) {
        if (blocked_domains.find(domain) != blocked_domains.end()) {
            return true;
        }
        size_t dotPos = domain.find('.');
        if (dotPos == std::string::npos) {
            break;
        }
        domain.remove_prefix(dotPos + 1);
    }
    return false;

}

std::string_view BlockConnectFilter::domainToLower(std::string_view host, std::span<char> bufferForDomain) {
    std::ranges::transform(host, std::begin(bufferForDomain),
                            [](unsigned char c) { return static_cast<char> (std::tolower(c)); });
    return {bufferForDomain.data(), host.size()};
}

FilterVerdict BlockConnectFilter::onRequest(http::request<http::string_body> &request) {
    auto host = request[http::field::host];
    if (host.empty() && request.method() == http::verb::connect) {
        host = request.target();
    }

    size_t colon = host.find(':');
    if (colon != std::string::npos) {
        host = host.substr(0, colon);
    }
    if (host.length() > 255) {
        return FilterVerdict::Deny;
    }
    std::array<char, 256> bufferForDomain {};
    std::string_view domain = domainToLower(host, bufferForDomain);
    if (findDomainAndItsParentToo(domain)) {
        return FilterVerdict::Deny;
    }
    return FilterVerdict::Allow;
}
