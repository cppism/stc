module;
#include <gtest/gtest.h>
module cppism.stc.test;

import cppism.stc;

using cppism::stc::Scope;
using cppism::stc::Stc;
using cppism::stc::Task;
using cppism::stc::test::TickCountUnit;
using cppism::stc::test::TickCountUnitEngine;
using cppism::stc::units::UnitEngine;

namespace {
struct WorkflowTest : public testing::Test {
    int value = -1;

    Task<> consume() {
        const std::shared_ptr<TickCountUnit> tickCountUnit(co_await Stc::unit<TickCountUnit>());
        value = co_await tickCountUnit->getNext();
    }
};
}

TEST_F(
    WorkflowTest,
    Workfow
) {
    value = -1;
    Scope scope({
        std::make_shared<TickCountUnitEngine>(),
    });

    scope.launch(&WorkflowTest::consume, this);
    scope.wait();
    ASSERT_EQ(1, value);

    scope.tick();
    ASSERT_EQ(1, value);

    scope.launch(&WorkflowTest::consume, this);
    ASSERT_EQ(1, value);

    scope.tick();
    ASSERT_EQ(3, value);
    scope.wait();
}