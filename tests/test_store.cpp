#include <catch2/catch_test_macros.hpp>
#include "KeyValueStore.h"

TEST_CASE("KeyValueStore - Набор из 7 тестов для каждой функции", "[store]") {
    auto& store = KeyValueStore::getInstance();

    SECTION("Функция set() и get() — 7 различных тестов") {
        // Тест 1: Стандартная запись и чтение (Позитивный)
        store.set("key1", "val1");
        REQUIRE(store.get("key1") == "val1");

        // Тест 2: Перезапись существующего ключа
        store.set("key1", "val_updated");
        REQUIRE(store.get("key1") == "val_updated");

        // Тест 3: Граничный случай — пустой ключ
        store.set("", "empty_key_value");
        REQUIRE(store.get("") == "empty_key_value");

        // Тест 4: Граничный случай — пустое значение
        store.set("empty_val_key", "");
        REQUIRE(store.get("empty_val_key") == "");

        // Тест 5: Работа со спецсимволами в ключе и значении
        store.set("user\nname", "vlad\t\r@@");
        REQUIRE(store.get("user\nname") == "vlad\t\r@@");

        // Тест 6: Запись очень длинной строки (Стресс-тест)
        std::string long_str(1000, 'A');
        store.set("long", long_str);
        REQUIRE(store.get("long") == long_str);

        // Теst 7: Негативный тест — чтение заведомо отсутствующего ключа
        REQUIRE(store.get("absent_key_999") == std::nullopt);
    }

    SECTION("Функция exists() — 7 различных тестов") {
        // Тест 1: Проверка существования стандартного ключа
        store.set("ex_key", "1");
        REQUIRE(store.exists("ex_key") == true);

        // Тест 2: Проверка отсутствия несуществующего ключа
        REQUIRE(store.exists("no_such_key_here") == false);

        // Тест 3: Проверка существования пустого ключа
        REQUIRE(store.exists("") == true);

        // Тест 4: Проверка ключа, значение которого — пустая строка
        REQUIRE(store.exists("empty_val_key") == true);

        // Тест 5: Проверка регистра букв (чувствительность к регистру)
        store.set("CASE", "lower");
        REQUIRE(store.exists("case") == false);

        // Тест 6: Проверка существования ключа со спецсимволами
        REQUIRE(store.exists("user\nname") == true);

        // Тест 7: Проверка ключа сразу после его удаления
        store.set("to_delete", "val");
        store.remove("to_delete");
        REQUIRE(store.exists("to_delete") == false);
    }

    SECTION("Функция remove() — 7 различных тестов") {
        // Тест 1: Удаление стандартного существующего ключа
        store.set("rem1", "v");
        store.remove("rem1");
        REQUIRE(store.exists("rem1") == false);

        // Тест 2: Удаление ключа, который уже был удален (Повторное удаление)
        REQUIRE_NOTHROW(store.remove("rem1"));

        // Тест 3: Удаление пустого ключа
        store.remove("");
        REQUIRE(store.exists("") == false);

        // Тест 4: Удаление ключа с длинным именем
        store.set("very_long_key_name_for_testing_purposes", "val");
        store.remove("very_long_key_name_for_testing_purposes");
        REQUIRE(store.exists("very_long_key_name_for_testing_purposes") == false);

        // Тест 5: Удаление несуществующего ключа (Негативный)
        REQUIRE_NOTHROW(store.remove("never_existed_key"));

        // Тест 6: Удаление ключа со спецсимволами
        store.remove("user\nname");
        REQUIRE(store.exists("user\nname") == false);

        // Тест 7: Проверка, что после удаления get() возвращает std::nullopt
        store.set("rem7", "data");
        store.remove("rem7");
        REQUIRE(store.get("rem7") == std::nullopt);
    }
}