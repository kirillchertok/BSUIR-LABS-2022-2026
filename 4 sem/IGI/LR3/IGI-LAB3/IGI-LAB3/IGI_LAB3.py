# -*- coding: cp1251 -*-

# Лабораторная работа 3
# Выполнил : Черток Кирилл Сергеевич
# Вариант : 23
# Дата разработки : 29.03.2024
# Версия LAST

import os
from datetime import datetime
from uu import Error
from Task1.in_out_task1 import main_task1 
from Task2.in_out_task2 import main_task2
from Task3.in_out_task3 import main_task3
from Task4.in_out_task4 import main_task4
from Task5.in_out_task5 import main_task5


# Функция проверки ввода номера задания
def input_task(prompt):
    while True:
        try:
            value = int(input(prompt))
            if 1 <= value <= 5:
                return value
            else:
                print("Число должно быть от 1 до 5.")
        except ValueError:
            print("Пожалуйста, введите номер задания.")

# Основная функция программы
def main(func):
    while True:
        # Команда очистки консоли
        os.system('cls' if os.name == 'nt' else 'clear')

        func()
        taskNumber = input_task("Введите номер задания : ")
        
        # Команда очистки консоли
        os.system('cls' if os.name == 'nt' else 'clear')
        
        # Выбор номера задания
        if(taskNumber == 1):
            main_task1()
        elif taskNumber == 2:
            main_task2()
        elif taskNumber == 3:
            main_task3()
        elif taskNumber == 4:
            main_task4()
        elif taskNumber == 5:
            main_task5()
            
        choice = input("\nХотите выбрать новое задание (да/нет)? ").lower()
        if choice != "да":
            break
 
# Декоратор
@main
def start_programm():
    print(datetime.now())
    

if __name__ == "__main__":
    main()
