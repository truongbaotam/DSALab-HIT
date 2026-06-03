////Bài 1: Merge Sort(Sắp xếp trộn)Ý tưởng : Chia mảng thành 2 nửa bằng nhau, đệ quy sắp xếp từng nửa rồi "trộn" (merge)chúng lại thành một mảng đồng nhất.
////Input : Một mảng số nguyên xáo trộn(Ví dụ : data = { 12, 11, 13, 5, 6, 7 }).
////Output : Mảng được sắp xếp tăng dần và tổng số phép so sánh thực tế để chứng minh độ phức tạp toán học $O(n \log n)$.
//#include <iostream>
//#include <vector>
//
//// Biến toàn cục để đếm số phép so sánh trên toàn bộ tiến trình trộn
//long long merge_comparisons = 0;
//
//// Hàm trộn hai mảng con đã sắp xếp
//void merge(std::vector<int>& arr, int left, int mid, int right) {
//    int n1 = mid - left + 1; // Kích thước mảng con bên trái
//    int n2 = right - mid;    // Kích thước mảng con bên phải
//
//    // Tạo các mảng tạm thời để chứa dữ liệu cũ
//    std::vector<int> L(n1), R(n2);
//    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
//    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
//
//    int i = 0, j = 0, k = left;
//    // Trộn hai mảng tạm vào mảng gốc arr[left..right]
//    while (i < n1 && j < n2) {
//        merge_comparisons++; // <-- QUAN TRỌNG: Đếm mỗi khi so sánh giá trị giữa 2 mảng con
//        if (L[i] <= R[j]) {
//            arr[k] = L[i]; i++;
//        }
//        else {
//            arr[k] = R[j]; j++;
//        }
//        k++;
//    }
//
//    // Sao chép các phần tử còn sót lại của mảng L nếu có
//    while (i < n1) { arr[k] = L[i]; i++; k++; }
//    // Sao chép các phần tử còn sót lại của mảng R nếu có
//    while (j < n2) { arr[k] = R[j]; j++; k++; }
//}
//
//// Hàm chia và đệ quy Merge Sort
//void mergeSort(std::vector<int>& arr, int left, int right) {
//    if (left < right) { // <-- QUAN TRỌNG: Điều kiện dừng đệ quy khi mảng chỉ còn 1 phần tử
//        int mid = left + (right - left) / 2; // Tìm điểm chia đôi, tránh tràn số
//
//        mergeSort(arr, left, mid);    // Đệ quy sắp xếp nửa bên trái
//        mergeSort(arr, mid + 1, right); // Đệ quy sắp xếp nửa bên phải
//
//        merge(arr, left, mid, right); // <-- QUAN TRỌNG: Thực hiện trộn hai nửa lại với nhau
//    }
//}
//
//int main() {
//    std::vector<int> data = { 12, 11, 13, 5, 6, 7 };
//    merge_comparisons = 0;
//
//    mergeSort(data, 0, data.size() - 1);
//
//    std::cout << "[Merge Sort] Mang sau khi xep: ";
//    for (int x : data) std::cout << x << " ";
//    std::cout << "\nTong so phep so sanh thuc te: " << merge_comparisons << "\n";
//    // Giải thích lý thuyết: Với n = 6, n*log2(6) ~ 6 * 2.58 = 15.48 bước. Thực tế chạy khoảng 11-13 bước so sánh.
//    return 0;
//}
//
//
//
//
//
//
////Bài 2: Quick Sort với các chiến lược chọn Pivot
////Ý tưởng : Chọn một phần tử làm chốt(Pivot).Phân hoạch mảng sao cho các phần tử nhỏ hơn pivot đứng trước, các phần tử lớn hơn đứng sau.Đệ quy cho hai nửa.
////
////Input : Mảng số nguyên ngẫu nhiên hoặc mảng ngược chiều để kiểm tra độ nhạy cảm của Pivot.
////
////Output : Số bước so sánh thay đổi dựa trên cách chọn Pivot(Đầu, Cuối, Giữa, Ngẫu nhiên).
//#include <iostream>
//#include <vector>
//#include <cstdlib>
//#include <ctime>
//
//long long quick_comps = 0;
//
//enum PivotStrategy { FIRST, LAST, MIDDLE, RANDOM };
//
//int partition(std::vector<int>& arr, int low, int high, PivotStrategy strategy) {
//    int pivot_idx = low;
//    // LỰA CHỌN VỊ TRÍ PIVOT THEO CHIẾN LƯỢC
//    if (strategy == LAST) {
//        pivot_idx = high;
//    }
//    else if (strategy == MIDDLE) {
//        pivot_idx = low + (high - low) / 2;
//    }
//    else if (strategy == RANDOM) {
//        pivot_idx = low + rand() % (high - low + 1);
//    }
//
//    // <-- QUAN TRỌNG: Luôn đưa Pivot về cuối mảng trước khi thực hiện phân hoạch Hoare/Lomuto
//    std::swap(arr[pivot_idx], arr[high]);
//
//    int pivot = arr[high]; // Giá trị chốt thực tế
//    int i = (low - 1);     // Chỉ số của phần tử nhỏ hơn chốt
//
//    for (int j = low; j <= high - 1; j++) {
//        quick_comps++; // <-- QUAN TRỌNG: Đếm số lần so sánh phần tử mảng với chốt Pivot
//        if (arr[j] < pivot) {
//            i++;
//            std::swap(arr[i], arr[j]); // Đẩy phần tử nhỏ hơn về nhóm bên trái
//        }
//    }
//    std::swap(arr[i + 1], arr[high]); // Đưa Pivot về đúng vị trí trung tâm phân ranh giới
//    return (i + 1); // Trả về vị trí của chốt
//}
//
//void quickSort(std::vector<int>& arr, int low, int high, PivotStrategy strategy) {
//    if (low < high) {
//        int pi = partition(arr, low, high, strategy); // <-- QUAN TRỌNG: Tìm điểm phân hoạch
//
//        quickSort(arr, low, pi - 1, strategy);  // Đệ quy sắp xếp nhánh trái (nhỏ hơn pivot)
//        quickSort(arr, pi + 1, high, strategy); // Đệ quy sắp xếp nhánh phải (lớn hơn pivot)
//    }
//}
//
//int main() {
//    srand(time(0));
//    std::vector<int> original = { 10, 7, 8, 9, 1, 5 };
//
//    std::vector<int> a = original; quick_comps = 0;
//    quickSort(a, 0, a.size() - 1, RANDOM);
//    std::cout << "[Quick Sort - Random Pivot] So buoc so sanh: " << quick_comps << "\n";
//    return 0;
//}
//
//
//
//
////Bài 3: Heap Sort(Sắp xếp vun đống) từ đầu
////Ý tưởng : Biến mảng thành một cấu trúc cây Nhị phân Max - Heap(cha lớn hơn con).Sau đó, liên tục lấy phần tử lớn nhất ở đỉnh cây đổi chỗ về cuối mảng và tái cấu trúc lại cây(Heapify).
////
////Input : Một mảng số nguyên bất kỳ.
////
////Output : In chi tiết mảng tại từng bước xây dựng đống lớn để dễ hình dung cơ chế hoạt động.
//#include <iostream>
//#include <vector>
//
//void printHeap(const std::vector<int>& arr, const std::string& label) {
//    std::cout << label << ": ";
//    for (int x : arr) std::cout << x << " ";
//    std::cout << "\n";
//}
//
//// Hàm vun đống một cây con có gốc tại chỉ số i trong mảng kích thước n
//void heapify(std::vector<int>& arr, int n, int i) {
//    int largest = i;       // Khởi tạo gốc cây là phần tử lớn nhất
//    int left = 2 * i + 1;  // <-- QUAN TRỌNG: Công thức tính vị trí con bên trái
//    int right = 2 * i + 2; // <-- QUAN TRỌNG: Công thức tính vị trí con bên phải
//
//    // Nếu con bên trái lớn hơn gốc cây hiện tại
//    if (left < n && arr[left] > arr[largest]) largest = left;
//
//    // Nếu con bên phải lớn hơn phần tử lớn nhất tính tới hiện tại
//    if (right < n && arr[right] > arr[largest]) largest = right;
//
//    // Nếu phần tử lớn nhất không còn nằm ở gốc i
//    if (largest != i) {
//        std::swap(arr[i], arr[largest]); // Đổi chỗ để đưa giá trị lớn lên trên
//
//        // <-- QUAN TRỌNG: Đệ quy tiếp tục vun đống lại cây con bị ảnh hưởng hạ tầng
//        heapify(arr, n, largest);
//    }
//}
//
//void heapSort(std::vector<int>& arr) {
//    int n = arr.size();
//
//    // BƯỚC 1: XÂY DỰNG MAX HEAP (Duyệt từ các nút nội bộ không phải lá ngược lên đỉnh)
//    std::cout << "--- TIẾN TRÌNH XÂY DỰNG HEAP ---\n";
//    for (int i = n / 2 - 1; i >= 0; i--) {
//        heapify(arr, n, i);
//        printHeap(arr, "Vun dong nut [" + std::to_string(i) + "]");
//    }
//
//    // BƯỚC 2: TRÍCH XUẤT TỪNG PHẦN TỬ TỪ HEAP VỀ CUỐI MẢNG
//    std::cout << "\n--- TIẾN TRÌNH SẮP XẾP CHÍNH THỨC ---\n";
//    for (int i = n - 1; i > 0; i--) {
//        std::swap(arr[0], arr[i]); // <-- QUAN TRỌNG: Đổi đỉnh đống (Max) về vị trí cuối mảng đã cô lập
//        heapify(arr, i, 0);        // <-- QUAN TRỌNG: Gọi heapify lại trên đống thu hẹp để tìm cực đại mới
//        printHeap(arr, "Trich xuat phan tu lon tiep theo");
//    }
//}
//
//int main() {
//    std::vector<int> data = { 4, 10, 3, 5, 1 };
//    heapSort(data);
//    return 0;
//}
//
//
//
//
//
//
//
////Bài 4: 🔥 Dự Án Mini — Sort Race(Cuộc đua Sắp xếp)
////Input : Tự động tạo lập hệ thống mảng có quy mô dữ liệu n = 1000, 10000, 100000 với 3 kịch bản : Random(Ngẫu nhiên), Sorted(Đã xếp), Reversed(Ngược chiều).
////
////Output : Tính thời gian chạy thực tế của cả 6 thuật toán và tự động xuất trực tiếp cấu trúc ra một file tên là sort_race_results.csv có thể mở trực tiếp bằng Excel.
//#include <iostream>
//#include <vector>
//#include <chrono>
//#include <fstream>
//#include <algorithm>
//#include <numeric>
//#include <random>
//
//// Định nghĩa các nguyên mẫu hàm cơ bản để gọi (Logic như các bài trước nhưng không có dòng lệnh in)
//void bubbleSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        bool swapped = false;
//        for (int j = 0; j < n - i - 1; ++j) {
//            if (arr[j] > arr[j + 1]) { std::swap(arr[j], arr[j + 1]); swapped = true; }
//        }
//        if (!swapped) break;
//    }
//}
//
//void selectionSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        int m = i;
//        for (int j = i + 1; j < n; ++j) if (arr[j] < arr[m]) m = j;
//        std::swap(arr[i], arr[m]);
//    }
//}
//
//void insertionSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 1; i < n; ++i) {
//        int k = arr[i]; int j = i - 1;
//        while (j >= 0 && arr[j] > k) { arr[j + 1] = arr[j]; j--; }
//        arr[j + 1] = k;
//    }
//}
//
//// Khai báo lại Merge, Quick, Heap bản tối ưu tốc độ cho cuộc đua
//void merge_core(std::vector<int>& arr, int l, int m, int r) {
//    int n1 = m - l + 1, n2 = r - m;
//    std::vector<int> L(n1), R(n2);
//    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
//    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
//    int i = 0, j = 0, k = l;
//    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
//    while (i < n1) arr[k++] = L[i++];
//    while (j < n2) arr[k++] = R[j++];
//}
//void mergeSort_race(std::vector<int>& arr, int l, int r) {
//    if (l < r) { int m = l + (r - l) / 2; mergeSort_race(arr, l, m); mergeSort_race(arr, m + 1, r); merge_core(arr, l, m, r); }
//}
//
//void quickSort_race(std::vector<int>& arr, int low, int high) {
//    if (low < high) {
//        int pivot = arr[low + (high - low) / 2]; // Chọn chốt ở giữa để tránh treo mảng tăng dần
//        int i = low, j = high;
//        while (i <= j) {
//            while (arr[i] < pivot) i++;
//            while (arr[j] > pivot) j--;
//            if (i <= j) { std::swap(arr[i], arr[j]); i++; j--; }
//        }
//        if (low < j) quickSort_race(arr, low, j);
//        if (i < high) quickSort_race(arr, i, high);
//    }
//}
//
//void heapify_race(std::vector<int>& arr, int n, int i) {
//    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
//    if (l < n && arr[l] > arr[largest]) largest = l;
//    if (r < n && arr[r] > arr[largest]) largest = r;
//    if (largest != i) { std::swap(arr[i], arr[largest]); heapify_race(arr, n, largest); }
//}
//void heapSort_race(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = n / 2 - 1; i >= 0; i--) heapify_race(arr, n, i);
//    for (int i = n - 1; i > 0; i--) { std::swap(arr[0], arr[i]); heapify_race(arr, i, 0); }
//}
//
//// HÀM ĐO THỜI GIAN CHẠY CHUNG
//double benchmarkSort(void (*sortFunc)(std::vector<int>&), std::vector<int> arr) {
//    auto start = std::chrono::high_resolution_clock::now();
//    sortFunc(arr);
//    auto end = std::chrono::high_resolution_clock::now();
//    return std::chrono::duration<double, std::milli>(end - start).count();
//}
//
//double benchmarkMerge(std::vector<int> arr) {
//    auto start = std::chrono::high_resolution_clock::now();
//    mergeSort_race(arr, 0, arr.size() - 1);
//    auto end = std::chrono::high_resolution_clock::now();
//    return std::chrono::duration<double, std::milli>(end - start).count();
//}
//
//double benchmarkQuick(std::vector<int> arr) {
//    auto start = std::chrono::high_resolution_clock::now();
//    quickSort_race(arr, 0, arr.size() - 1);
//    auto end = std::chrono::high_resolution_clock::now();
//    return std::chrono::duration<double, std::milli>(end - start).count();
//}
//
//int main() {
//    // <-- QUAN TRỌNG: Khởi tạo file CSV để ghi luồng dữ liệu bảng điểm cuộc đua
//    std::ofstream csvFile("sort_race_results.csv");
//    csvFile << "Kich ban,Thuat toan,n=1000 (ms),n=10000 (ms),n=100000 (ms)\n";
//
//    std::vector<std::string> labels = { "Ngau nhien", "Da sap xep", "Nguoc chieu" };
//    std::vector<int> sizes = { 1000, 10000, 100000 };
//
//    std::mt19937 rng(1337);
//
//    for (int mode = 0; mode < 3; ++mode) {
//        std::cout << "Dang chay dua kich ban: " << labels[mode] << "...\n";
//
//        std::vector<std::vector<int>> test_cases(3);
//        for (int s = 0; s < 3; ++s) {
//            int n = sizes[s];
//            test_cases[s].resize(n);
//            if (mode == 0) { // Ngẫu nhiên
//                for (int i = 0; i < n; ++i) test_cases[s][i] = rng() % 100000;
//            }
//            else if (mode == 1) { // Đã xếp tăng dần
//                std::iota(test_cases[s].begin(), test_cases[s].end(), 0);
//            }
//            else { // Ngược chiều giảm dần
//                std::iota(test_cases[s].begin(), test_cases[s].end(), 0);
//                std::reverse(test_cases[s].begin(), test_cases[s].end());
//            }
//        }
//
//        // Chạy đua đo đạc hiệu năng từng thuật toán
//        std::vector<std::string> algo_names = { "Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", "Quick Sort", "Heap Sort" };
//
//        for (size_t a = 0; a < algo_names.size(); ++a) {
//            csvFile << labels[mode] << "," << algo_names[a];
//            for (int s = 0; s < 3; ++s) {
//                double t = 0;
//                // Thiết lập cơ chế Timeout (Bỏ qua nếu mảng quá lớn mà chạy O(n^2)) để tránh treo máy ứng dụng
//                if (sizes[s] == 100000 && a < 3 && mode != 1) {
//                    csvFile << ",timeout";
//                    continue;
//                }
//
//                if (a == 0) t = benchmarkSort(bubbleSort, test_cases[s]);
//                else if (a == 1) t = benchmarkSort(selectionSort, test_cases[s]);
//                else if (a == 2) t = benchmarkSort(insertionSort, test_cases[s]);
//                else if (a == 3) t = benchmarkMerge(test_cases[s]);
//                else if (a == 4) t = benchmarkQuick(test_cases[s]);
//                else if (a == 5) t = benchmarkSort(heapSort_race, test_cases[s]);
//
//                csvFile << "," << t;
//            }
//            csvFile << "\n";
//        }
//    }
//
//    csvFile.close(); // <-- QUAN TRỌNG: Đóng luồng ghi để lưu dữ liệu file CSV hoàn chỉnh
//    std::cout << "CUỘC ĐUA KẾT THÚC! Vui long mo file 'sort_race_results.csv' de xem bang điểm.\n";
//    return 0;
//}
//
//
//
//
//
//
