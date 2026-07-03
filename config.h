#ifndef CONFIG_H
#define CONFIG_H

#include <nlohmann/json.hpp>
#include <fstream>
#include <string>
#include <iostream>

using json = nlohmann::json;

class Config {
    public:
        std::string clientId;
        std::string clientSecret;
        std::string channelName;

        static Config Load() {
            Config config;
            std::ifstream file("config.json");
            if (!file.is_open()) {
                throw std::runtime_error("Could not open config.json");
                return config;
            }

            json data;
            file >> data;

            config.clientId = data["client_id"];
            config.clientSecret = data["client_secret"];
            config.channelName = data["channel_name"];

            return config;
        };
}

#endif