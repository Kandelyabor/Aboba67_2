#include <iostream>
#include <string>
#include "TrainList.h"
#include "FileTask.h"
#include "Exception.h"

void showMenu() {
    std::cout << "\n================ МЕНЮ ПОЛЬЗОВАТЕЛЯ ================\n";
    std::cout << "1. Добавить поезд в конец списка\n";
    std::cout << "2. Добавить поезд на определенную позицию\n";
    std::cout << "3. Редактировать запись о поезде\n";
    std::cout << "4. Удалить запись о поезде\n";
    std::cout << "5. Вывести все поезда\n";
    std::cout << "6. Упорядочить по времени отправления (сортировка)\n";
    std::cout << "7. Поиск поездов по пункту назначения\n";
    std::cout << "8. Задание 2: Найти цитаты в файле\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите действие: ";
}

int main() {
    TrainList trainList;
    int choice = -1;

    while (choice != 0) {
        try {
            showMenu();
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::string dummy;
                std::cin >> dummy;
                throw CustomException("Некорректный ввод пункта меню! Ожидалось число.");
            }

            switch (choice) {
                case 1: {
                    TRAIN t;
                    std::cin >> t;
                    trainList.push_back(t);
                    std::cout << "Поезд успешно добавлен!\n";
                    break;
                }
                case 2: {
                    std::cout << "Введите индекс для вставки (от 0 до " << trainList.getSize() << "): ";
                    size_t idx;
                    if (!(std::cin >> idx)) throw CustomException("Ожидался числовой индекс!");
                    TRAIN t;
                    std::cin >> t;
                    trainList.insert(idx, t);
                    std::cout << "Поезд успешно вставлен на позицию " << idx << "!\n";
                    break;
                }
                case 3: {
                    if (trainList.getSize() == 0) {
                        std::cout << "Список пуст, нечего редактировать.\n";
                        break;
                    }
                    std::cout << "Введите индекс поезда для редактирования: ";
                    size_t idx;
                    if (!(std::cin >> idx)) throw CustomException("Ожидался числовой индекс!");
                    TRAIN t;
                    std::cin >> t;
                    trainList.edit(idx, t);
                    std::cout << "Запись успешно обновлена!\n";
                    break;
                }
                case 4: {
                    if (trainList.getSize() == 0) {
                        std::cout << "Список пуст, нечего удалять.\n";
                        break;
                    }
                    std::cout << "Введите индекс поезда для удаления: ";
                    size_t idx;
                    if (!(std::cin >> idx)) throw CustomException("Ожидался числовой индекс!");
                    trainList.remove(idx);
                    std::cout << "Запись удалена!\n";
                    break;
                }
                case 5: {
                    std::cout << "\n--- Список поездов ---\n";
                    trainList.printAll();
                    break;
                }
                case 6: {
                    trainList.sortByTime();
                    std::cout << "Список успешно отсортирован по времени отправления!\n";
                    break;
                }
                case 7: {
                    std::cout << "Введите пункт назначения для поиска: ";
                    std::string dest;
                    std::getline(std::cin >> std::ws, dest);
                    trainList.searchByDestination(dest);
                    break;
                }
                case 8: {
                    std::cout << "Введите путь к текстовому файлу (например, test.txt): ";
                    std::string fname;
                    std::cin >> fname;
                    processQuotesFromFile(fname);
                    break;
                }
                case 0:
                    std::cout << "Завершение работы программы.\n";
                    break;
                default:
                    std::cout << "Неверный пункт меню, попробуйте снова.\n";
                    break;
            }
        } catch (const CustomException& e) {
            std::cerr << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cerr << "[STD EXCEPTION]: " << e.what() << "\n";
        }
    }

    return 0;
}
