import matplotlib.pyplot as plt

# Данные
tools = ['VS Code', 'IntelliJ IDEA', 'Visual Studio', 'PyCharm', 'Другие']
values = [73, 30, 28, 25, 20]  # VS Code взят как среднее между 70 и 75

# Цвета
colors = ['#007acc', '#f57c00', '#7e57c2', '#21a366', '#9e9e9e']

# Создание графика
plt.figure(figsize=(10, 6))
bars = plt.bar(tools, values, color=colors, edgecolor='black')

# Подписи значений
for bar, value in zip(bars, values):
    plt.text(
        bar.get_x() + bar.get_width() / 2,
        bar.get_height() + 1,
        f'{value}%',
        ha='center',
        va='bottom',
        fontsize=10
    )

# Оформление
plt.title('Популярность сред разработки', fontsize=14)
plt.xlabel('Среда разработки', fontsize=12)
plt.ylabel('Процент (%)', fontsize=12)
plt.ylim(0, 80)
plt.grid(axis='y', linestyle='--', alpha=0.6)

plt.tight_layout()

# Сохранение
plt.savefig("ide_popularity_bar_chart.png", dpi=300, bbox_inches="tight")
plt.close()