import matplotlib.pyplot as plt

# Данные
dbms = ['PostgreSQL', 'MySQL', 'SQLite', 'MongoDB', 'Microsoft SQL Server']
values = [45, 40, 30, 25, 20]

# Цвета
colors = ['#3366cc', '#ff9900', '#109618', '#990099', '#dc3912']

# Создание графика
plt.figure(figsize=(12, 6))
bars = plt.bar(dbms, values, color=colors, edgecolor='black')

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
plt.title('Популярность систем управления базами данных', fontsize=14)
plt.xlabel('СУБД', fontsize=12)
plt.ylabel('Процент (%)', fontsize=12)
plt.ylim(0, 55)
plt.grid(axis='y', linestyle='--', alpha=0.6)

plt.tight_layout()

# Сохранение
plt.savefig("dbms_popularity_bar_chart.png", dpi=300, bbox_inches="tight")
plt.close()