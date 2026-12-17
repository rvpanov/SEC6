#include "RuleRepository.h"
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

using nlohmann::json;

std::vector<Rule> RuleRepository::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    
    if (!in) {
        throw std::runtime_error("Cannot open rules file: " + path);
    }

    json j;
    
    try {
        in >> j;
    }
    catch (const json::parse_error& e) {
        throw std::runtime_error(
            std::string("Invalid JSON format in ") + path + ": " + e.what()
        );
    }

    if (!j.contains("rules") || !j["rules"].is_array()) {
        throw std::runtime_error("Rules file must contain array field 'rules'");
    }

    std::vector<Rule> out;
    
    for (const auto& r : j["rules"]) {
        Rule rule;
        
        rule.id = r.at("id").get<std::string>();
        rule.vulnerable = r.at("vulnerable").get<std::string>();
        rule.severity = r.at("severity").get<std::string>();
        
        rule.cwe = r.value("cwe", std::string(""));
        rule.safeAlternative = r.at("recommendation").get<std::string>();
        rule.message = r.at("problem").get<std::string>();
        
        out.push_back(rule);
    }

    return out;
}