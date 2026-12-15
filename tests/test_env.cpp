#include <gtest/gtest.h>

#include "Attacks.h"
#include "Zobrist.h"

namespace {
class InitEnvironment : public ::testing::Environment {
public:
  void SetUp() override {
    Attacks::init();
    Zobrist::init();
  }
};
} // namespace

static testing::Environment *const init_env =
    ::testing::AddGlobalTestEnvironment(new InitEnvironment);