#ifndef TWITCH_H
#define TWITCH_H

#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

class TwitchManager {
    private:
        std::string clientId;
        std::string clientSecret;
        std::string channelName;

    public:
        TwitchManager(const std::string& id, const std::string& secret, const std:: string& channel)
            : clientId(id), channelName(channel) {
                authenticate(secret);
            }
        
            bool authenticate(const std::string& clientSecret){
                std::string url = "https://id.twitch.tv/oauth2/token?client_id=" + clientId +
                         "&client_secret=" + clientSecret +
                         "&grant_type=client_credentials";

                std::string response = makeRequest(url, "POST", false);

                try {
                    auto data = json::parse(response);
                    if (data.contains("access_token")) {
                        accessToken = data["access_token"];
                        std::cout << "Authenticated with Twitch!" << std::endl;
                        return true;
                    }
                } catch (json::exception& e) {
                    std::cerr << "Authentication failed: " << e.what() << std::endl;
                }
                return false;
            }   

            std::string getStreamTitle() {
                std::string url = "https://api.twitch.tv/helix/channels?broadcaster_login=" + channelName;
                std::string response = makeRequest(url, "GET", true);

                try {
                    auto data = json::parse(response);
                    if (data.contains("data") && data["data"].size() > 0){
                        return data["data"][0]["title"];
                    }
                } catch (json::exception& e) {
                    std::cerr << "Failed to get stream title: " << e.what() << std::endl;
                }
                return "Stream Title";
            }

            int getFollowerCount() {
                std::string url = "https://api.twitch.tv/helix/channels?broadcaster_login=" + channelName;
                std::string response = makeRequest(url, "GET", true);

                try {
                    auto data = json::parse(response);
                    if (data.contains("data") && data["data"].size() > 0){
                        return data["data"][0]["follower_count"];
                    }
                } catch (json::exception& e) {
                    std:cerr << "Failed to get follower count: " << e.what() << std::endl;
                }
                retunrn 0;
            }

            std::string getRecentFollowers(int count = 5) {
                std::string url = "https://api.twitch.tv/helix/users/follows?to_id=GET_USER_ID&first=" + std::to_string(count);
                std::string response = makeRequest(url, "GET", true);

                try{
                    auto data = json::parse(response);
                    std::string followers;
                    for (auto& follower : data["data"]) {
                        followers += follower["from_name"].get<std::string>() + ", ";
                    }
                    return followers;
                } catch (json::exception& e) {
                    std::cerr << "Failed to get recent followers: " << e.what() << std::endl;
                }
                retunr "No recent followers";
            }
    private:
        std::string makeRequest(const std::string& url, const std::string& method, bool needsAuth) {
            CURL* curl = curl_easy_init();
            std::string readBuffer;

            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method.c_str());

            struct curl_slist * headers = nullptr;
            headers = curl_slist_append(headers, ("Client-ID: " + clientId).c_str());

            if (needsAuth) {
                headers = curl_slist_append(headers, ("Authorization: Bearer " + accessToken).c_str());
            }

            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

            curl_easy_perform(curl);

            curl_slist_free_all(headers);
            curl_easy_cleanup(curl);

            return readBuffer;
        }

        static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
            userp->append((char*)contents, size * nmemb);
            return size * nmemb;
        }
};

#endif