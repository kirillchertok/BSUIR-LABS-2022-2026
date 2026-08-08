import numpy as np
import matplotlib.pyplot as plt
import scipy.stats as stats

def calculate_between_group_variance(data, bins):
    overall_mean = np.mean(data)
    group_means = []
    group_sizes = []
    
    for i in range(len(bins) - 1):
        group_data = data[(data >= bins[i]) & (data < bins[i+1])]
        if len(group_data) > 0:
            group_means.append(np.mean(group_data))
            group_sizes.append(len(group_data))
    
    between_group_variance = np.sum(
        group_sizes * (np.array(group_means) - overall_mean)**2
    ) / len(data)
    
    return between_group_variance

# Генерация данных
np.random.seed(42)
data = np.random.normal(loc=50, scale=10, size=40).astype(int)

print(f"{data}\n")

# Основные характеристики
mode_result = stats.mode(data, keepdims=True)
mode = mode_result.mode[0] if mode_result.count[0] > 1 else "Не определена"
median = np.median(data)
mean = np.mean(data)
variance = np.var(data, ddof=1)
std_dev = np.sqrt(variance)
coef_variation = std_dev / mean * 100
homogeneity = "Однородная" if coef_variation < 33 else "Неоднородная"

# Удаление выбросов
Q1, Q3 = np.percentile(data, [25, 75])
IQR = Q3 - Q1
lower_bound, upper_bound = Q1 - 1.5 * IQR, Q3 + 1.5 * IQR
filtered_data = data[(data >= lower_bound) & (data <= upper_bound)]

if len(filtered_data) < 30:
    print("Внимание: после удаления выбросов выборка стала слишком малой.")

# Разбиение на интервалы
n = len(filtered_data)
s = max(2, min(int(1 + np.log2(n)), 10))
hist, bins = np.histogram(filtered_data, bins=s)

# Визуализация
plt.figure(figsize=(10, 5))
plt.hist(filtered_data, bins=s, edgecolor='black', alpha=0.7, label="Гистограмма")
plt.plot(bins[:-1] + np.diff(bins) / 2, hist, marker="o", linestyle='-', color="red", label="Полигон")
plt.title("Гистограмма и полигон частот")
plt.xlabel("Значения")
plt.ylabel("Частота")
plt.legend()
plt.grid(True)
plt.savefig("histogram_polygon.png")
plt.show()

# Расчет групповых дисперсий
def calculate_group_variance(data, bins):
    group_variances = []
    group_sizes = []
    for i in range(len(bins) - 1):
        group_data = data[(data >= bins[i]) & (data < bins[i+1])]
        if len(group_data) > 1:
            group_variances.append(np.var(group_data, ddof=1))
            group_sizes.append(len(group_data))
    return np.array(group_variances), np.array(group_sizes)

group_variances, group_sizes = calculate_group_variance(filtered_data, bins)
if len(group_variances) == 0:
    print("Ошибка: все группы пусты.")
within_group_variance = np.sum(group_variances * group_sizes) / np.sum(group_sizes)
between_group_variance = np.var([np.mean(filtered_data[(filtered_data >= bins[i]) & (filtered_data < bins[i+1])]) for i in range(len(bins)-1) if len(filtered_data[(filtered_data >= bins[i]) & (filtered_data < bins[i+1])]) > 0], ddof=1)

total_variance = within_group_variance + between_group_variance

bins_minus_1 = np.histogram_bin_edges(filtered_data, bins=max(2, s-1))
bins_plus_1 = np.histogram_bin_edges(filtered_data, bins=s+1)

bg_variance_minus_1 = calculate_between_group_variance(filtered_data, bins_minus_1)
bg_variance_plus_1 = calculate_between_group_variance(filtered_data, bins_plus_1)

within_group_variance_minus_1 = np.sum(calculate_group_variance(filtered_data, bins_minus_1)[0] * calculate_group_variance(filtered_data, bins_minus_1)[1]) / np.sum(calculate_group_variance(filtered_data, bins_minus_1)[1])
total_variance_minus_1 = within_group_variance_minus_1 + bg_variance_minus_1

proportion_minus_1 = (bg_variance_minus_1 / total_variance_minus_1) * 100

within_group_variance_plus_1 = np.sum(calculate_group_variance(filtered_data, bins_plus_1)[0] * calculate_group_variance(filtered_data, bins_plus_1)[1]) / np.sum(calculate_group_variance(filtered_data, bins_plus_1)[1])
total_variance_plus_1 = within_group_variance_plus_1 + bg_variance_plus_1

proportion_plus_1 = (bg_variance_plus_1 / total_variance_plus_1) * 100

results = [
    ["Мода", mode],
    ["Медиана", median],
    ["Среднее", round(mean, 2)],
    ["Дисперсия", round(variance, 2)],
    ["Стандартное отклонение", round(std_dev, 2)],
    ["Коэффициент вариации", f"{round(coef_variation, 2)}%"],
    ["Однородность выборки", homogeneity],
    ["Число интервалов", s],
    ["Выбросов удалено", len(data) - len(filtered_data)],
    ["Внутригрупповая дисперсия", round(within_group_variance, 2)],
    ["Межгрупповая дисперсия", round(between_group_variance, 2)],
    ["Сумма дисперсий", round(total_variance, 2)],
    ["Доля межгрупповой дисперсии при s-1", f"{round(proportion_minus_1, 2)}%"],
    ["Доля межгрупповой дисперсии при s+1", f"{round(proportion_plus_1, 2)}%"],
]

# Вывод результатов
for row in results:
    print(f"{row[0]:<35} - {row[1]}")

# Проверка несмещённости среднего
true_mean = 50
n_samples = 1000
sample_size = 40
mean_estimates = []

for _ in range(n_samples):
    data_sample = np.random.normal(loc=true_mean, scale=10, size=sample_size)
    mean_estimates.append(np.mean(data_sample))

estimated_mean = np.mean(mean_estimates)
print(f"\nПроверка несмещённости среднего:")
print(f"Истинное среднее: {true_mean}, Оценка среднего: {estimated_mean}")

true_variance = 100
sample_sizes = [10, 50, 100, 500, 1000]
variance_estimates = []

for n in sample_sizes:
    data_sample = np.random.normal(loc=50, scale=10, size=n)
    variance_estimates.append(np.var(data_sample, ddof=1))

print(f"\nПроверка состоятельности дисперсии:")
for n, estimate in zip(sample_sizes, variance_estimates):
    print(f"Объём выборки: {n}, Оценка дисперсии: {estimate}")