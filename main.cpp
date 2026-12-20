#include "PetriNet.h"

int main() {
    std::setlocale(LC_ALL,"RUS");
    PetriNet net;

    // Позиции компьютеров
    net.addPlace("ПК1 готовит", 1);
    net.addPlace("ПК1 ждёт");

    net.addPlace("ПК2 готовит", 1);
    net.addPlace("ПК2 ждёт");

    // Очередь
    net.addPlace("Очередь");
    net.addPlace("Свободные места", 2);

    // Состояния принтера
    net.addPlace("Принтер свободен", 1);
    net.addPlace("Печать");
    net.addPlace("Пауза");
    net.addPlace("Напечатано");

    // Первый компьютер
    net.addTransition("ПК1 подготовил");

    net.addInputArc("ПК1 готовит", "ПК1 подготовил");
    net.addOutputArc("ПК1 подготовил", "ПК1 ждёт");

    net.addTransition("ПК1 отправил");

    net.addInputArc("ПК1 ждёт", "ПК1 отправил");
    net.addInputArc("Свободные места", "ПК1 отправил");

    net.addOutputArc("ПК1 отправил", "Очередь");
    net.addOutputArc("ПК1 отправил", "ПК1 готовит");

    // Второй компьютер
    net.addTransition("ПК2 подготовил");

    net.addInputArc("ПК2 готовит", "ПК2 подготовил");
    net.addOutputArc("ПК2 подготовил", "ПК2 ждёт");

    net.addTransition("ПК2 отправил");

    net.addInputArc("ПК2 ждёт", "ПК2 отправил");
    net.addInputArc("Свободные места", "ПК2 отправил");

    net.addOutputArc("ПК2 отправил", "Очередь");
    net.addOutputArc("ПК2 отправил", "ПК2 готовит");

    // Получение задания принтером
    net.addTransition("Взять задание");

    net.addInputArc("Очередь", "Взять задание");
    net.addInputArc("Принтер свободен", "Взять задание");

    net.addOutputArc("Взять задание", "Печать");
    net.addOutputArc("Взять задание", "Свободные места");

    // Завершение печати
    net.addTransition("Завершить печать");

    net.addInputArc("Печать", "Завершить печать");

    net.addOutputArc("Завершить печать", "Принтер свободен");
    net.addOutputArc("Завершить печать", "Напечатано");

    // Закончилась бумага
    net.addTransition("Кончилась бумага");

    net.addInputArc("Печать", "Кончилась бумага");
    net.addOutputArc("Кончилась бумага", "Пауза");

    // Оператор пополнил лоток
    net.addTransition("Оператор добавил бумагу");

    net.addInputArc("Пауза", "Оператор добавил бумагу");
    net.addOutputArc("Оператор добавил бумагу", "Печать");

    // Моделирование процесса
    net.fire("ПК1 подготовил");
    net.fire("ПК1 отправил");

    net.fire("ПК2 подготовил");
    net.fire("ПК2 отправил");

    net.fire("Взять задание");

    net.fire("Кончилась бумага");
    net.fire("Оператор добавил бумагу");

    net.fire("Завершить печать");

    net.printMarking();

    return 0;
}