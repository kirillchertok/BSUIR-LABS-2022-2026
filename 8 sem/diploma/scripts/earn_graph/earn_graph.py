import matplotlib.pyplot as plt

years = [2014, 2016, 2018, 2020, 2022, 2024]
revenue = [1.9, 4.6, 9.2, 13.6, 17.5, 20.4]

plt.figure(figsize=(10, 6))
plt.plot(years, revenue, marker='o', linewidth=2.5, color='royalblue')

for x, y in zip(years, revenue):
    plt.text(x, y + 0.4, f'{y}', ha='center', fontsize=10)

plt.title('Доход по годам', fontsize=14)
plt.xlabel('Год')
plt.ylabel('Доход, млрд $')
plt.xticks(years)
plt.grid(True, linestyle='--', alpha=0.6)

plt.tight_layout()
plt.savefig('revenue_chart.png', dpi=300)
plt.show()