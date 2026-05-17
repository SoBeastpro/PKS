#include "TransactionContext.h"
#include <iostream>
#include <cassert>

// Самостоятельная мини-программа для проверки сценария ROLLBACK
int main() {
    std::cout << "[Scenario Test 2] Running Rollback Scenario...\n";

    TransactionContext client2;
    client2.set("secure_key", "original_data");

    client2.begin();
    client2.set("secure_key", "corrupted_data");
    assert(client2.get("secure_key") == "corrupted_data");

    // Откатываем транзакцию
    client2.rollback();

    // Данные должны вернуться к исходным
    assert(client2.get("secure_key") == "original_data");

    std::cout << "[Scenario Test 2] SUCCESS: Rollback scenario passed flawlessly!\n";
    return 0;
}