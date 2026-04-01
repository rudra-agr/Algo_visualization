#include <graphics.h>
#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;
const int BAR_COUNT = 20;
const int DELAY = 2;

vector<int> arr;
int barWidth;

void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

int getMaxElement(const vector<int> &v) {
    int maxVal = v[0];
    for (int i = 1; i < v.size(); ++i) {
        if (v[i] > maxVal)
            maxVal = v[i];
    }
    return maxVal;
}

void initialize() {
    initwindow(WIDTH, HEIGHT, "Sorting Visualization");
    arr.resize(BAR_COUNT);
    barWidth = WIDTH / BAR_COUNT;

    for (int i = 0; i < BAR_COUNT; ++i) {
        arr[i] = rand() % 400 + 50;
    }
}

void drawArray(int highlight1 = -1, int highlight2 = -1) {
    cleardevice();
    int maxHeight = getMaxElement(arr);
    for (int i = 0; i < BAR_COUNT; ++i) {
        int barHeight = (arr[i] * (HEIGHT - 50)) / maxHeight;
        if (i == highlight1 || i == highlight2) {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
        } else {
            setcolor(BLUE);
            setfillstyle(SOLID_FILL, BLUE);
        }
        bar(i * barWidth, HEIGHT - barHeight, (i + 1) * barWidth - 2, HEIGHT);
    }
    delay(DELAY);
}

void bubbleSort() {
    for (int i = 0; i < BAR_COUNT - 1; ++i) {
        for (int j = 0; j < BAR_COUNT - i - 1; ++j) {
            drawArray(j, j + 1);
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                drawArray(j, j + 1);
            }
        }
    }
    drawArray();
}

void selectionSort() {
    for (int i = 0; i < BAR_COUNT - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < BAR_COUNT; ++j) {
            drawArray(i, j);
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            drawArray(i, minIdx);
        }
    }
    drawArray();
}

void insertionSort() {
    for (int i = 1; i < BAR_COUNT; ++i) {
        int key = arr[i];
        int j = i - 1;
        drawArray(i, j);
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            drawArray(j, j + 1);
            j--;
        }
        arr[j + 1] = key;
        drawArray(j + 1);
    }
    drawArray();
}

void merge(int low, int mid, int high) {
    vector<int> left, right;
    for (int i = low; i <= mid; ++i)
        left.push_back(arr[i]);
    for (int i = mid + 1; i <= high; ++i)
        right.push_back(arr[i]);

    int i = 0, j = 0, k = low;
    while (i < left.size() && j < right.size()) {
        drawArray(k);
        if (left[i] <= right[j]) {
            arr[k++] = left[i++];
        } else {
            arr[k++] = right[j++];
        }
        drawArray(k - 1);
    }
    while (i < left.size()) {
        arr[k++] = left[i++];
        drawArray(k - 1);
    }
    while (j < right.size()) {
        arr[k++] = right[j++];
        drawArray(k - 1);
    }
}

void mergeSort(int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(low, mid);
        mergeSort(mid + 1, high);
        merge(low, mid, high);
    }
}

int partition(int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        drawArray(j, high);
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
            drawArray(i, j);
        }
    }
    swap(arr[i + 1], arr[high]);
    drawArray(i + 1, high);
    return i + 1;
}

void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

int main() {
    initialize();
    drawArray();
    cout << "Select sorting algorithm:\n1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\n4. Merge Sort\n5. Quick Sort\nEnter choice (1-5): ";
    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            bubbleSort();
            break;
        case 2:
            selectionSort();
            break;
        case 3:
            insertionSort();
            break;
        case 4:
            mergeSort(0, BAR_COUNT - 1);
            break;
        case 5:
            quickSort(0, BAR_COUNT - 1);
            break;
        default:
            cout << "Invalid choice!\n";
            closegraph();
            return 1;
    }

    drawArray();
    cout << "Sorting complete! Press any key to exit.\n";
    getch();
    closegraph();
    return 0;
}
