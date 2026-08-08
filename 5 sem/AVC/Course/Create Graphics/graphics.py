import matplotlib.pyplot as plt
import numpy as np

# Функция для чтения данных из файла
def read_data(file_name):
    numbers = []
    data_11400H = []
    data_12500H = []
    
    with open(file_name, 'r') as file:
        for line in file:
            if line.startswith('Number:'):
                numbers.append(int(line.split(': ')[1]))
            elif line.startswith('11400H:'):
                data_11400H.append(float(line.split(': ')[1]))
            elif line.startswith('12500H:'):
                data_12500H.append(float(line.split(': ')[1]))
    
    return numbers, data_11400H, data_12500H

# Файлы и их названия для графиков
files_and_titles = {
    "1HP.txt": "Одно ядро с HP",
    "allHP.txt": "Все ядра с HP",
    "1HPoff.txt": "Одно ядро без HP",
    "allHPoff.txt": "Все ядра без HP"
}

# Построение графиков
for file_name, title in files_and_titles.items():
    numbers, data_11400H, data_12500H = read_data(file_name)
    # print(numbers)
    # print("---------------")
    # print(data_11400H)
    # print("---------------")
    # print(data_12500H)
    # print("---------------")
    
    plt.figure(figsize=(10, 6))
    plt.plot(numbers, data_11400H, label="11400H", color="blue")
    plt.plot(numbers, data_12500H, label="12500H", color="red")
    
    plt.xscale("log")
    plt.xlabel("Число", fontsize=12)
    plt.ylabel("Время выполнения, с", fontsize=12)
    plt.title(title, fontsize=14)
    plt.legend(title="Легенда", fontsize=10, loc="lower right")
    plt.grid(True, which="both", linestyle="--", linewidth=0.5)
    
    # Сохранение графика как PNG
    plt.savefig(f"{file_name.replace('.txt', '')}.png")
    plt.close()

print("Графики успешно построены и сохранены.")