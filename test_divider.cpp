#include <gtest/gtest.h>
#include <stdexcept>
#include "device.cpp"

// 1. Проверка, что делитель правильно делит поток на 3 равных выхода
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

// Проверка, что сумма вых потоков = вх потоку
TEST(DividerTest, MassConservation) {
    streamcounter = 0;
    Divider d1(2);

    auto s_in = std::make_shared<Stream>(++streamcounter);
    auto s_out1 = std::make_shared<Stream>(++streamcounter);
    auto s_out2 = std::make_shared<Stream>(++streamcounter);

    s_in->setMassFlow(10.0);
    d1.addInput(s_in);
    d1.addOutput(s_out1);
    d1.addOutput(s_out2);

    d1.updateOutputs();

    double total_output = s_out1->getMassFlow() + s_out2->getMassFlow();
    EXPECT_NEAR(total_output, 10.0, 0.01);
}

// Проверка, что поток не изменился с 1 выходом
TEST(DividerTest, SingleOutput) {
    streamcounter = 0;
    Divider d1(1); // Всего 1 выход

    auto s_in = std::make_shared<Stream>(++streamcounter);
    auto s_out = std::make_shared<Stream>(++streamcounter);

    s_in->setMassFlow(8.0);
    d1.addInput(s_in);
    d1.addOutput(s_out);

    d1.updateOutputs();

    EXPECT_NEAR(s_out->getMassFlow(), 8.0, 0.01); // Должен остаться тем же
}

// Проверка, что выдаст исключение, если нет вх потока
TEST(DividerTest, ThrowsWhenNoInput) {
    streamcounter = 0;
    Divider d1(2);
    auto s_out = std::make_shared<Stream>(++streamcounter);
    d1.addOutput(s_out);
    
    EXPECT_THROW(d1.updateOutputs(), const char*);
}

// Проверка, что выдаст исключение если нет вых потоков
TEST(DividerTest, ThrowsWhenNoOutputs) {
    streamcounter = 0;
    Divider d1(2);
    auto s_in = std::make_shared<Stream>(++streamcounter);
    s_in->setMassFlow(10.0);
    d1.addInput(s_in);
    
    EXPECT_THROW(d1.updateOutputs(), const char*);
}

// Проверка, что нельзя добавить больше 1 входа
TEST(DividerTest, ThrowsWhenTooManyInputs) {
    streamcounter = 0;
    Divider d1(2); 

    auto s_in1 = std::make_shared<Stream>(++streamcounter);
    auto s_in2 = std::make_shared<Stream>(++streamcounter); // Лишний вход
    auto s_out = std::make_shared<Stream>(++streamcounter);

    d1.addInput(s_in1);
    
    EXPECT_THROW(d1.addInput(s_in2), const char*);
}

void runDividerTests() {
    // аргументы для GoogleTest
    int argc = 1;
    char arg0[] = "test_divider";
    char* argv[] = {arg0, nullptr};
    
    ::testing::InitGoogleTest(&argc, argv);
    RUN_ALL_TESTS();
}