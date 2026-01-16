#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

void removespace(std::string &str)
{
    while (str[0] == ' ')
        str = str.substr(1);

    while (str[str.size() - 1] == ' ')
        str = str.substr(0, str.size() - 1);
}

struct Config
{
    std::map<std::string, std::vector<std::string>> config;

    template <typename T>
    std::vector<T> get(const std::string &name, const T &default_val = T{})
    {
        auto it = config.find(name);
        if (it == config.end())
        {
            std::cerr << "Warn :" << name << " not exist in config file" << std::endl;
            return std::vector<T>{default_val};
        }

        try
        {
            std::vector<T> result;
            for (auto &s : it->second)
            {
                if constexpr (std::is_same_v<T, int>)
                {
                    result.push_back(std::stoi(s));
                }
                else if constexpr (std::is_same_v<T, float>)
                {
                    result.push_back(std::stof(s));
                }
                else if constexpr (std::is_same_v<T, double>)
                {
                    result.push_back(std::stod(s));
                }
                else if constexpr (std::is_same_v<T, std::string>)
                {
                    result.push_back(s);
                }
                
            }
            return result;
        }
        catch (const std::exception &e)
        {
            throw std::runtime_error("convert" + name + "error:" + e.what());
            
        }
        return std::vector<T>{default_val};
    }

    
    void set(const std::string &name, const std::vector<std::string> &val)
    {
        config[name] = val;
    }

    void parser(const std::string &filename)
    {
        std::ifstream ifs(filename);
        if (!ifs)
        {
            std::cerr << "Cannot open file" << std::endl;
            return;
        }

        std::string data;
        while (std::getline(ifs, data))
        {

            std::string name_ = data.substr(0, data.find(':'));
            data = data.substr(data.find(':') + 1);
            if (data.size() < 1)
                continue;
            std::string value_ = data.substr(0, data.find('#'));
            if (value_.size() < 1)
                continue;
            removespace(name_);
            removespace(value_);
            std::vector<std::string> tokens;
            std::string token;

            std::istringstream iss(value_);

            while (iss >> token)
            {
                tokens.push_back(token);
            }

            config[name_] = tokens;
        }
    }
};