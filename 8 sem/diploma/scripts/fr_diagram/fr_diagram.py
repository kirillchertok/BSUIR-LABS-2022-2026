import matplotlib.pyplot as plt

# Данные
labels = ['React', 'Angular', 'Vue', 'Svelte', 'Другие']
sizes = [41, 20, 18, 5, 15]  # React взят как среднее между 40 и 42
colors = ['#61dafb', '#dd1b16', '#42b883', '#ff3e00', '#9e9e9e']

# Построение диаграммы
plt.figure(figsize=(8, 8))
plt.pie(
    sizes,
    labels=labels,
    colors=colors,
    autopct='%1.1f%%',
    startangle=140,
    wedgeprops={'edgecolor': 'black'}
)

plt.title('Популярность frontend-фреймворков', fontsize=14)
plt.tight_layout()

# Сохранение
plt.savefig("frontend_frameworks_pie_chart.png", dpi=300, bbox_inches="tight")
plt.close()