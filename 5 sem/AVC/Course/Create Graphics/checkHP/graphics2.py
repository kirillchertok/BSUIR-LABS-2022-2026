import matplotlib.pyplot as plt
import math

def parse_file(file_path):
    numbers = []
    hp_values = []
    hpoff_values = []

    try:
        with open(file_path, 'r') as file:
            for line in file:
                if line.startswith("Number:"):
                    number = int(line.split(":")[1].strip())
                    numbers.append(number)
                elif line.startswith("HP:"):
                    hp = float(line.split(":")[1].strip())
                    hp_values.append(hp)
                elif line.startswith("HPoff:"):
                    hpoff = float(line.split(":")[1].strip())
                    hpoff_values.append(hpoff)
    except Exception as e:
        print(f"Ошибка при чтении файла {file_path}: {e}")

    return numbers, hp_values, hpoff_values

def plot_graph(numbers, hp_values, hpoff_values, title, output_file):
    plt.figure(figsize=(10, 6))

    # Логарифмическая шкала для оси X
    plt.xscale('log')

    # Построение графиков
    plt.plot(numbers, hp_values, label='HP', color='blue')
    plt.plot(numbers, hpoff_values, label='HPoff', color='red')

    # Настройки графика
    plt.title(title)
    plt.xlabel('Число')
    plt.ylabel('Время выполнения, с')
    plt.legend()

    # Сохранение графика
    plt.savefig(output_file)
    plt.close()

# Настройки для графиков
file_configurations = [
    ("1_11400H.txt", "Одно ядро на 11400H", "1_11400H.png"),
    ("all_11400H.txt", "Все ядра на 11400H", "all_11400H.png"),
    ("1_12500H.txt", "Одно ядро на 12500H", "1_12500H.png"),
    ("all_12500H.txt", "Все ядра на 12500H", "all_12500H.png")
]

# Обработка файлов и построение графиков
for file_path, title, output_file in file_configurations:
    numbers, hp_values, hpoff_values = parse_file(file_path)
    if len(numbers) == len(hp_values) == len(hpoff_values):
        plot_graph(numbers, hp_values, hpoff_values, title, output_file)
        print(f"График для {file_path} успешно сохранён как {output_file}")
    else:
        print(f"Ошибка: несовпадение размеров данных в файле {file_path}")