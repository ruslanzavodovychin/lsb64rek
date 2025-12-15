#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <algorithm>

std::vector<double> create_random_array(int n) {
    std::vector<double> arr(n);
    // Для генерації більш різноманітних дійсних чисел
    for (int i = 0; i < n; ++i) {
        // Випадкове число від -50.0 до 50.0 (для прикладу)
        arr[i] = (static_cast<double>(rand()) / RAND_MAX) * 100.0 - 50.0;
        // Перетворюємо деякі значення на непарні/парні для тестування завдання 2
        // Гарантуємо, що кожне третє число є цілим непарним (або дуже близьким до нього)
        if (i % 3 == 0) {
            long long int_val = static_cast<long long>(arr[i]);
            if (int_val % 2 == 0) int_val += (arr[i] > 0 ? 1 : -1); // Робимо непарним
            arr[i] = static_cast<double>(int_val);
        }
    }
    return arr;
}

void print_array(const std::vector<double>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << std::fixed << std::setprecision(2) << arr[i];
        if (i < arr.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;
}

// Функція сортування непарних елементів (залишено ітеративно)
void sort_odd_elements_descending_iterative(std::vector<double>& arr) {
    std::vector<double> odd_values;
    std::vector<int> odd_indices;

    for (int i = 0; i < arr.size(); ++i) {
        // Перевірка на непарність: abs(round(element)) % 2 != 0
        long long int_part = static_cast<long long>(std::round(arr[i]));
        if (std::abs(int_part) % 2 != 0) {
            odd_values.push_back(arr[i]);
            odd_indices.push_back(i);
        }
    }

    std::sort(odd_values.begin(), odd_values.end(), std::greater<double>());

    for (size_t i = 0; i < odd_values.size(); ++i) {
        arr[odd_indices[i]] = odd_values[i];
    }
}

double calculate_positive_sum_recursive(const std::vector<double>& arr, size_t index = 0) {
    // Базовий випадок: дійшли до кінця масиву
    if (index >= arr.size()) {
        return 0.0;
    }

    double current_value = arr[index] > 0 ? arr[index] : 0.0;
    return current_value + calculate_positive_sum_recursive(arr, index + 1);
}

int find_max_abs_index_recursive_helper(const std::vector<double>& arr, size_t index, int max_abs_index) {
    // Базовий випадок: дійшли до кінця масиву
    if (index >= arr.size()) {
        return max_abs_index;
    }

    // Перевірка: чи поточний елемент має більший модуль, ніж поточний максимум
    if (std::abs(arr[index]) > std::abs(arr[max_abs_index])) {
        max_abs_index = index;
    }

    // Рекурсивний виклик: переходимо до наступного елемента
    return find_max_abs_index_recursive_helper(arr, index + 1, max_abs_index);
}

int find_max_abs_index_recursive(const std::vector<double>& arr) {
    if (arr.empty()) return -1;
    // Починаємо з індексу 0 як початкового максимуму
    return find_max_abs_index_recursive_helper(arr, 1, 0);
}

int find_min_abs_index_recursive_helper(const std::vector<double>& arr, size_t index, int min_abs_index) {
    // Базовий випадок: дійшли до кінця масиву
    if (index >= arr.size()) {
        return min_abs_index;
    }

    // Перевірка: чи поточний елемент має менший модуль, ніж поточний мінімум
    if (std::abs(arr[index]) < std::abs(arr[min_abs_index])) {
        min_abs_index = index;
    }

    // Рекурсивний виклик: переходимо до наступного елемента
    return find_min_abs_index_recursive_helper(arr, index + 1, min_abs_index);
}

int find_min_abs_index_recursive(const std::vector<double>& arr) {
    if (arr.empty()) return -1;
    // Починаємо з індексу 0 як початкового мінімуму
    return find_min_abs_index_recursive_helper(arr, 1, 0);
}

double calculate_product_recursive_helper(const std::vector<double>& arr, int start, int end) {
    // Базовий випадок: діапазон порожній або досягли кінця
    if (start >= end) {
        return 1.0; // Добуток порожньої множини дорівнює 1.0
    }

    // Рекурсивний випадок: множимо поточний елемент на добуток решти
    return arr[start] * calculate_product_recursive_helper(arr, start + 1, end);
}

double calculate_product_between_min_max_abs_recursive(const std::vector<double>& arr) {
    if (arr.size() < 2) return 0.0; // Недостатньо елементів

    int max_abs_idx = find_max_abs_index_recursive(arr);
    int min_abs_idx = find_min_abs_index_recursive(arr);

    int start_index = std::min(max_abs_idx, min_abs_idx);
    int end_index = std::max(max_abs_idx, min_abs_idx);

    // Діапазон елементів *між* індексами: [start_index + 1, end_index)
    return calculate_product_recursive_helper(arr, start_index + 1, end_index);
}

// --- Головна функція ---

void recursive_solution() {
    // Введення параметра n
    int n;
    std::cout << "Введіть розмір масиву n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Некоректне значення n. Використовуємо n=10 за замовчуванням." << std::endl;
        n = 10;
    }
    srand(time(0)); // Ініціалізація генератора випадкових чисел

    // 1. Формування масиву
    std::vector<double> arr = create_random_array(n);
    std::vector<double> modified_arr = arr; // Копія для модифікації

    std::cout << "\n--- Рекурсивний спосіб ---\n" << std::endl;

    // 2. Виведення початкового масиву
    std::cout << "Початковий масив: " << std::endl;
    print_array(arr);

    // 3. Обчислення суми додатних елементів (1.1)
    double sum_positive = calculate_positive_sum_recursive(arr);
    std::cout << "Сума додатних елементів (1.1): " << std::fixed << std::setprecision(2) << sum_positive << std::endl;

    // 4. Обчислення добутку між min/max abs (1.2)
    double product = calculate_product_between_min_max_abs_recursive(arr);
    std::cout << "Добуток елементів між max/min за модулем (1.2): " << std::fixed << std::setprecision(2) << product << std::endl;

    // 5. Модифікація масиву (сортування непарних) (2)
    sort_odd_elements_descending_iterative(modified_arr);

    // 6. Виведення модифікованого масиву
    std::cout << "\nМодифікований масив (непарні за спаданням): " << std::endl;
    print_array(modified_arr);
}

int main() {
    recursive_solution();
    return 0;
}