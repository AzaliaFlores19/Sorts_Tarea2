#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;
using namespace std::chrono;

void bubbleSort(vector<int>& array) {
    int n = array.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (array[j] > array[j + 1]) 
                swap(array[j], array[j + 1]);
        }
    }
}

void selectionSort(vector<int>& array) {
    int n = array.size();
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (array[j] < array[min]) min = j;
        }
        swap(array[i], array[min]);
    }
}

void insertionSort(vector<int>& array) {
    int n = array.size();
    for (int i = 1; i < n; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }
}

void merge(vector<int>& array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int j = 0; j < n2; j++) R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { array[k] = L[i]; i++; }
        else { array[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { array[k] = L[i]; i++; k++; }
    while (j < n2) { array[k] = R[j]; j++; k++; }
}

void mergeSort(vector<int>& array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(array, left, mid);
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

int partition(vector<int>& array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            swap(array[i], array[j]);
        }
    }
    swap(array[i + 1], array[high]);
    return (i + 1);
}

void quickSort(vector<int>& array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

void heapify(vector<int>& array, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && array[l] > array[largest]) largest = l;
    if (r < n && array[r] > array[largest]) largest = r;
    if (largest != i) {
        swap(array[i], array[largest]);
        heapify(array, n, largest);
    }
}

void heapSort(vector<int>& array) {
    int n = array.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(array, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(array[0], array[i]);
        heapify(array, i, 0);
    }
}

vector<int> generateRandomArray(int size) {
    vector<int> array(size);
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100000; 
    }
    return array;
}

int readInt() {
    int value;
    while (true) {
        if (cin >> value) return value;
        cout << "Entrada invalida. Por favor ingrese un numero." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int askForSize() {
    int optionSize = 0;
    int sizeChosen = 0;
    do {
        cout << "\n--- SELECCIONE EL TAMANO DEL ARREGLO ---\n";
        cout << "1. Pequeno (100 elementos)\n";
        cout << "2. Mediano (10,000 elementos)\n";
        cout << "3. Muy Grande  (100,000 elementos)\n";
        cout << "Seleccione una opcion (1-3): ";
        optionSize = readInt();

        if (optionSize == 1) sizeChosen = 100;
        else if (optionSize == 2) sizeChosen = 10000;
        else if (optionSize == 3) sizeChosen = 100000;
        else cout << "Por favor ingrese un numero entre 1 y 3." << endl;
    } while (optionSize < 1 || optionSize > 3);
    
    return sizeChosen;  
}

int main() {
    srand(time(0)); 
    int optionSort = 0;

    do {
        cout << "\n=================================================\n";
        cout << "         MENU DE ANALISIS DE ORDENAMIENTOS       \n";
        cout << "=================================================\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Merge Sort\n";
        cout << "5. Quick Sort\n";
        cout << "6. Heap Sort\n";
        cout << "7. Ejecutar TODOS los algoritmos seguidos\n";
        cout << "8. Salir del programa\n";
        cout << "-------------------------------------------------\n";
        cout << "Seleccione una opcion (1-8): ";
        optionSort = readInt();

        if (optionSort >= 1 && optionSort <= 6) {
            int sizeChosen = askForSize();
            vector<int> array = generateRandomArray(sizeChosen);
            string sortName = "";

            if (sizeChosen == 100000 && optionSort <= 3) {
                cout << "\nProcesando esto puede tardar unos segundos...\n";
            }

            auto start = high_resolution_clock::now();

            switch (optionSort) {
                case 1: sortName = "Bubble Sort"; bubbleSort(array); break;
                case 2: sortName = "Selection Sort"; selectionSort(array); break;
                case 3: sortName = "Insertion Sort"; insertionSort(array); break;
                case 4: sortName = "Merge Sort"; mergeSort(array, 0, array.size() - 1); break;
                case 5: sortName = "Quick Sort"; quickSort(array, 0, array.size() - 1); break;
                case 6: sortName = "Heap Sort"; heapSort(array); break;
            }
            auto end = high_resolution_clock::now();
            duration<double> durationSeconds = end - start;

            cout << "\n>>> RESULTADO DE LA MEDICION <<<\n";
            cout << "Algoritmo : " << sortName << "\n";
            cout << "Tamano    : " << sizeChosen << " elementos\n";
            cout << "Tiempo    : " << fixed << setprecision(6) << durationSeconds.count() << " segundos (s)\n";
            cout << "            " << durationSeconds.count() * 1000 << " milisegundos (ms)\n";
            cout << "=================================================\n";
        }
        else if (optionSort == 7) {
            int sizeChosen = askForSize();
            
            vector<int> baseArray = generateRandomArray(sizeChosen);
            
            cout << "\n=================================================\n";
            cout << "   EJECUTANDO TODOS LOS SORTS CON N = " << sizeChosen << "\n";
            cout << "   (Por favor espere a que terminen todos...)\n";
            cout << "=================================================\n";

            vector<string> names = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", "Quick Sort", "Heap Sort"};
            
            for (int i = 1; i <= 6; i++) {
                vector<int> arrayCopy = baseArray;
                
                if (sizeChosen == 100000 && i <= 3) {
                    cout << "-> Procesando " << names[i-1] << " (Esto puede tardar unos segundos)..." << endl;
                } else {
                    cout << "-> Procesando " << names[i-1] << "..." << endl;
                }

                auto start = high_resolution_clock::now();
                switch (i) {
                    case 1: bubbleSort(arrayCopy); break;
                    case 2: selectionSort(arrayCopy); break;
                    case 3: insertionSort(arrayCopy); break;
                    case 4: mergeSort(arrayCopy, 0, arrayCopy.size() - 1); break;
                    case 5: quickSort(arrayCopy, 0, arrayCopy.size() - 1); break;
                    case 6: heapSort(arrayCopy); break;
                }
                auto end = high_resolution_clock::now();
                duration<double> durationSeconds = end - start;

                cout << "   Tiempo: " << fixed << setprecision(6) << durationSeconds.count() << " segundos\n\n";
            }
            cout << "=================================================\n";
        }
        else if (optionSort != 8) {
            cout << "Por favor ingrese un numero entre 1 y 8." << endl;
        }

    } while (optionSort != 8);

    cout << "\nPrograma finalizado!!!!\n";
    return 0;
}