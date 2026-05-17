#include "TransactionContext.h"
#include "KeyValueStore.h"
#include <iostream>
#include <cassert>

// Самостоятельная мини-программа для проверки сценария изоляции
int main() {
    std::cout << "[Scenario Test 1] Running Isolation Scenario...\n";

    KeyValueStore& global_store = KeyValueStore::getInstance();
    global_store.set("account", "100");

    TransactionContext client1;
    client1.begin();
    client1.set("account", "250");

    // Проверяем изоляцию: клиент видит свои изменения, а глобальная база — нет (Read Committed)
    assert(client1.get("account") == "250");
    assert(global_store.get("account") == "100");

    client1.commit();

    // После коммита глобальная база должна обновиться
    assert(global_store.get("account") == "250");

    std::cout << "[Scenario Test 1] SUCCESS: Isolation scenario passed flawlessly!\n";
    return 0;
}