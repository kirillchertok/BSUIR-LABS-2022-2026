import matplotlib.pyplot as plt

# Данные
languages = ['JavaScript', 'TypeScript', 'Python', 'Java', 'C#']
values = [65, 35, 48, 30, 27]

# Создание графика
plt.figure(figsize=(10, 6))
bars = plt.bar(languages, values, color=['gold', 'lightskyblue', 'lightgreen', 'lightcoral', 'violet'], edgecolor='black')

# Подписи значений над столбцами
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
plt.title('Популярность языков программирования', fontsize=14)
plt.xlabel('Язык программирования', fontsize=12)
plt.ylabel('Процент (%)', fontsize=12)
plt.ylim(0, 75)
plt.grid(axis='y', linestyle='--', alpha=0.6)

plt.tight_layout()

# Сохранение
plt.savefig("programming_languages_bar_chart.png", dpi=300, bbox_inches="tight")
plt.close()