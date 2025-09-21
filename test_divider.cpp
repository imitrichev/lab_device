#include <gtest/gtest.h>
#include "device.cpp" 

TEST(DividerTest, DividesFlowEqually) {
    streamcounter = 0;
    Divider d1(3);

    auto s_in = std::make_shared<Stream>(++streamcounter);
    auto s_out1 = std::make_shared<Stream>(++streamcounter);
    auto s_out2 = std::make_shared<Stream>(++streamcounter);
    auto s_out3 = std::make_shared<Stream>(++streamcounter);

    s_in->setMassFlow(12.0);
    d1.addInput(s_in);
    d1.addOutput(s_out1);
    d1.addOutput(s_out2);
    d1.addOutput(s_out3);

    d1.updateOutputs();

    EXPECT_NEAR(s_out1->getMassFlow(), 4.0, POSSIBLE_ERROR);
    EXPECT_NEAR(s_out2->getMassFlow(), 4.0, POSSIBLE_ERROR);
    EXPECT_NEAR(s_out3->getMassFlow(), 4.0, POSSIBLE_ERROR);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}