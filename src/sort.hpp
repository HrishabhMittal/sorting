#include <cstddef>
#include <utility>
#include <vector>

template <typename T> void bubble_sort(std::vector<T> &vec) {
    for (size_t i = 0; i < vec.size(); i++) {
        for (size_t j = 0; j < vec.size() - i - 1; j++) {
            if (vec[j] > vec[j + 1])
                std::swap(vec[j], vec[j + 1]);
        }
    }
}

template <typename T> void selection_sort(std::vector<T> &vec) {
    for (size_t i = 0; i < vec.size(); i++) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < vec.size(); j++) {
            if (vec[j] < vec[min_idx])
                min_idx = j;
        }
        std::swap(vec[i], vec[min_idx]);
    }
}

template <typename T> void insertion_sort(std::vector<T> &vec) {
    for (size_t i = 1; i < vec.size(); i++) {
        T key = vec[i];
        int j = i - 1;
        while (j >= 0 && vec[j] > key) {
            vec[j + 1] = vec[j];
            j--;
        }
        vec[j + 1] = key;
    }
}

template <typename T> void gnome_sort(std::vector<T> &vec) {
    size_t index = 0;
    while (index < vec.size()) {
        if (index == 0 || vec[index] >= vec[index - 1])
            index++;
        else {
            std::swap(vec[index], vec[index - 1]);
            index--;
        }
    }
}

template <typename T> void shell_sort(std::vector<T> &vec) {
    for (size_t gap = vec.size() / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < vec.size(); i++) {
            T temp = vec[i];
            size_t j;
            for (j = i; j >= gap && vec[j - gap] > temp; j -= gap) {
                vec[j] = vec[j - gap];
            }
            vec[j] = temp;
        }
    }
}

template <typename T> void cocktail_shaker_sort(std::vector<T> &vec) {
    bool swapped = true;
    int start = 0, end = vec.size() - 1;
    while (swapped) {
        swapped = false;
        for (int i = start; i < end; ++i) {
            if (vec[i] > vec[i + 1]) {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
        swapped = false;
        --end;
        for (int i = end - 1; i >= start; --i) {
            if (vec[i] > vec[i + 1]) {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
            }
        }
        ++start;
    }
}

template <typename T> void quick_sort(std::vector<T> &vec, int low=0, int high=-1) {
    if (high==-1) high=vec.size()-1;
    if (low < high) {
        T pivot = vec[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (vec[j] < pivot) {
                i++;
                std::swap(vec[i], vec[j]);
            }
        }
        std::swap(vec[i + 1], vec[high]);
        int pi = i + 1;
        quick_sort(vec, low, pi - 1);
        quick_sort(vec, pi + 1, high);
    }
}

template <typename T> void comb_sort(std::vector<T> &vec) {
    size_t gap = vec.size();
    bool swapped = true;
    while (gap != 1 || swapped) {
        gap = (gap * 10) / 13;
        if (gap < 1)
            gap = 1;
        swapped = false;
        for (size_t i = 0; i < vec.size() - gap; i++) {
            if (vec[i] > vec[i + gap]) {
                std::swap(vec[i], vec[i + gap]);
                swapped = true;
            }
        }
    }
}

template <typename T> void heapify(std::vector<T> &vec, int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && vec[l] > vec[largest])
        largest = l;
    if (r < n && vec[r] > vec[largest])
        largest = r;
    if (largest != i) {
        std::swap(vec[i], vec[largest]);
        heapify(vec, n, largest);
    }
}
template <typename T> void heap_sort(std::vector<T> &vec) {
    int n = vec.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(vec, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(vec[0], vec[i]);
        heapify(vec, i, 0);
    }
}

template <typename T> void merge(std::vector<T> &vec, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    std::vector<T> L(n1), R(n2);
    for (int i = 0; i < n1; i++)
        L[i] = vec[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = vec[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        vec[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1)
        vec[k++] = L[i++];
    while (j < n2)
        vec[k++] = R[j++];
}
template <typename T> void merge_sort(std::vector<T> &vec, int l=0, int r=-1) {
    if (r==-1) r=vec.size()-1;
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(vec, l, m);
        merge_sort(vec, m + 1, r);
        merge(vec, l, m, r);
    }
}
