#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "../include/Awards.h"  

using namespace awards;
using ::testing::InSequence;

// Stub for RankList
class StubRankList : public RankList {
public:
    StubRankList() : i(0) {
        recipients.push_back("Alpha");
        recipients.push_back("Bravo");
        recipients.push_back("Charlie");
    }

    std::string getNext() override {
        if (i < recipients.size()) {
            return recipients[i++];
        } else {
            return "";  
        }
    }

private:
    std::vector<std::string> recipients;
    size_t i;
};

// Mock for AwardCeremonyActions
class MockAwardCeremonyActions : public AwardCeremonyActions {
public:
    MOCK_METHOD(void, playAnthem, (), (override));
    MOCK_METHOD(void, turnOffTheLightsAndGoHome, (), (override));
    MOCK_METHOD(void, awardBronze, (std::string recipient), (override));
    MOCK_METHOD(void, awardSilver, (std::string recipient), (override));
    MOCK_METHOD(void, awardGold, (std::string recipient), (override));
};

// Test
TEST(AwardsTests, performAwardCeremonyCallsInOrder) {
    StubRankList rankListStub;
    MockAwardCeremonyActions mockActions;
    InSequence seq;

    EXPECT_CALL(mockActions, playAnthem()).Times(1);
    EXPECT_CALL(mockActions, awardBronze("Alpha")).Times(1);
    EXPECT_CALL(mockActions, awardSilver("Bravo")).Times(1);
    EXPECT_CALL(mockActions, awardGold("Charlie")).Times(1);
    EXPECT_CALL(mockActions, turnOffTheLightsAndGoHome()).Times(1);

    performAwardCeremony(rankListStub, mockActions);
}

//End
