#include <gtest/gtest.h>
#include "RuleRepository.h"

TEST(RuleRepositoryTest, LoadRules) {
    auto rules = RuleRepository::loadFromFile("rules/default_rules.json");
    EXPECT_FALSE(rules.empty());
}
