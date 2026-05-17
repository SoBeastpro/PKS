#include <catch2/catch_test_macros.hpp> // Официальный заголовок v3
#include "TransactionContext.h"
#include "Command.h"

TEST_CASE("TransactionContext Unit & Scenario Tests", "[tx]") {
    TransactionContext tx;

    SECTION("Сценарий 1: Чтение и запись вне транзакции (IdleState)") {
        tx.set("outside", "pure_value");
        REQUIRE(tx.get("outside") == "pure_value");
        REQUIRE(tx.getStateName() == "IDLE");
    }

    SECTION("Сценарий 2: Изоляция ACTIVE транзакции до COMMIT") {
        tx.set("base_key", "original");

        tx.begin();
        REQUIRE(tx.getStateName() == "ACTIVE");

        tx.set("base_key", "dirty_value");
        REQUIRE(tx.get("base_key") == "dirty_value");
        REQUIRE(KeyValueStore::getInstance().get("base_key") == "original");

        tx.commit();
        REQUIRE(tx.getStateName() == "IDLE");
        REQUIRE(KeyValueStore::getInstance().get("base_key") == "dirty_value");
    }

    SECTION("Сценарий 3: Откат транзакции (ROLLBACK)") {
        tx.set("rollback_key", "secure");

        tx.begin();
        tx.set("rollback_key", "compromised");

        tx.rollback();
        REQUIRE(tx.get("rollback_key") == "secure");
    }

    SECTION("Сценарий 4: Тестирование паттерна Interpreter и Command") {
        std::vector<std::string> tokens = {"SET", "cmd_key", "cmd_val"};
        auto cmd = CommandParser::parse(tokens);
        
        REQUIRE(cmd != nullptr);
        std::string res = cmd->execute(tx);
        REQUIRE(res == "OK\n");
        REQUIRE(tx.get("cmd_key") == "cmd_val");
    }
}