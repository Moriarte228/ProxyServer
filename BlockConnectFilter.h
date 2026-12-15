//
// Created by tvysh on 12/13/26.
//

#ifndef PROXYYOUTUBESERVER_BLOCKCONNECTFILTER_H
#define PROXYYOUTUBESERVER_BLOCKCONNECTFILTER_H
#include <unordered_set>

#include "IProxyFilter.h"


class BlockConnectFilter: public IProxyFilter {
private:
    struct StringHash {
        using is_transparent = void;
        size_t operator()(std::string_view sv) const noexcept {
            return std::hash<std::string_view>{}(sv);
        }
    };

    std::unordered_set<std::string, StringHash, std::equal_to<>> blocked_domains = {
        // 2. Популярные отвлекающие площадки (для проверки родительского контроля)
        "tiktok.com",
        "twitch.tv",
        "instagram.com",
        "vk.com",
        "pinterest.com",

        // 3. Рекламные и трекинговые сети (круто для теста: сайт откроется, но реклама на нём исчезнет!)
        "doubleclick.net",
        "googlesyndication.com",
        "google-analytics.com",
        "mc.yandex.ru",
        "an.yandex.ru",
        "https://vk.com",

        // 4. Удобный тестовый домен (безопасная пустышка из стандарта RFC для тестов в curl/браузере)
        "example.com"
    };

    bool findDomainAndItsParentToo(std::string_view domain);

    std::string_view domainToLower(std::string_view domain, std::span<char> bufferForDomain);

public:
    FilterVerdict onRequest(http::request<http::string_body> &request) override;
};


#endif //PROXYYOUTUBESERVER_BLOCKCONNECTFILTER_H
