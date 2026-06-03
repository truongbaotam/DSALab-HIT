////Bài 1: Cài đặt 3 thuật toán và in từng bước
////Input: Một mảng số nguyên xáo trộn(Ví dụ : data = { 5, 2, 9, 1, 6 }).
////
////Output : Trạng thái của mảng được in ra màn hình console sau mỗi vòng lặp lớn để theo dõi dịch chuyển
//#include <iostream>
//#include <vector>
//
//void printArray(const std::vector<int>& arr) {
//    for (int x : arr) std::cout << x << " ";
//    std::cout << "\n";
//}
//
//// 1. BUBBLE SORT
//void bubbleSortPrint(std::vector<int> arr) {
//    std::cout << "--- BUBBLE SORT ---\nBan dau: "; printArray(arr);
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        for (int j = 0; j < n - i - 1; ++j) {
//            if (arr[j] > arr[j + 1]) { // <-- QUAN TRỌNG: Kiểm tra cặp kề nhau có sai thứ tự không
//                std::swap(arr[j], arr[j + 1]); // <-- QUAN TRỌNG: Hoán vị để đẩy phần tử lớn về cuối
//            }
//        }
//        std::cout << "Buoc " << i + 1 << ": "; printArray(arr); // In mảng sau mỗi lượt quét lớn
//    }
//}
//
//// 2. SELECTION SORT
//void selectionSortPrint(std::vector<int> arr) {
//    std::cout << "\n--- SELECTION SORT ---\nBan dau: "; printArray(arr);
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        int min_idx = i; // <-- QUAN TRỌNG: Tạm thời coi phần tử đầu đoạn chưa xếp là nhỏ nhất
//        for (int j = i + 1; j < n; ++j) {
//            if (arr[j] < arr[min_idx]) {
//                min_idx = j; // <-- QUAN TRỌNG: Cập nhật chỉ số của phần tử nhỏ nhất thực tế
//            }
//        }
//        std::swap(arr[i], arr[min_idx]); // <-- QUAN TRỌNG: Đổi chỗ phần tử nhỏ nhất về vị trí đúng đầu đoạn
//        std::cout << "Buoc " << i + 1 << ": "; printArray(arr);
//    }
//}
//
//// 3. INSERTION SORT
//void insertionSortPrint(std::vector<int> arr) {
//    std::cout << "\n--- INSERTION SORT ---\nBan dau: "; printArray(arr);
//    int n = arr.size();
//    for (int i = 1; i < n; ++i) {
//        int key = arr[i]; // <-- QUAN TRỌNG: Giá trị của "quân bài" cần tìm vị trí để chèn
//        int j = i - 1;
//        // Dịch chuyển các phần tử đứng trước lớn hơn key sang phải 1 đơn vị
//        while (j >= 0 && arr[j] > key) { // <-- QUAN TRỌNG: So sánh điều kiện chèn
//            arr[j + 1] = arr[j]; // Dịch phần tử sang phải
//            j--;
//        }
//        arr[j + 1] = key; // <-- QUAN TRỌNG: Thả quân bài vào vị trí trống đã tạo ra
//        std::cout << "Buoc " << i << ": "; printArray(arr);
//    }
//}
//
//int main() {
//    std::vector<int> data = { 5, 2, 9, 1, 6 };
//    bubbleSortPrint(data);
//    selectionSortPrint(data);
//    insertionSortPrint(data);
//    return 0;
//}
//
//
//
//
////Bài 2: Đếm số phép so sánh và hoán vị
////Input : Mảng ngẫu nhiên chứa 100 phần tử cố định từ bộ sinh số ngẫu nhiên std::mt19937.
////
////Output : Bảng dữ liệu thống kê chính xác số lần phần mềm phải tính toán logic so sánh dữ liệu và số lần thay đổi ô nhớ(hoán vị)
//#include <iostream>
//#include <vector>
//#include <iomanip>
//#include <random>
//
//struct SortMetric { long long comps = 0; long long swaps = 0; };
//
//SortMetric bubbleSortMetric(std::vector<int> arr) {
//    SortMetric m; int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        for (int j = 0; j < n - i - 1; ++j) {
//            m.comps++; // <-- QUAN TRỌNG: Đếm mọi phép so sánh kề nhau
//            if (arr[j] > arr[j + 1]) {
//                std::swap(arr[j], arr[j + 1]);
//                m.swaps++; // <-- QUAN TRỌNG: Đếm số lần tráo đổi giá trị
//            }
//        }
//    }
//    return m;
//}
//
//SortMetric selectionSortMetric(std::vector<int> arr) {
//    SortMetric m; int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        int min_idx = i;
//        for (int j = i + 1; j < n; ++j) {
//            m.comps++; // <-- QUAN TRỌNG: Mỗi lần tìm min đều phải thực hiện so sánh
//            if (arr[j] < arr[min_idx]) min_idx = j;
//        }
//        if (min_idx != i) {
//            std::swap(arr[i], arr[min_idx]);
//            m.swaps++; // <-- QUAN TRỌNG: Đổi chỗ duy nhất 1 lần mỗi vòng lặp ngoài
//        }
//    }
//    return m;
//}
//
//SortMetric insertionSortMetric(std::vector<int> arr) {
//    SortMetric m; int n = arr.size();
//    for (int i = 1; i < n; ++i) {
//        int key = arr[i]; int j = i - 1;
//        while (j >= 0) {
//            m.comps++; // <-- QUAN TRỌNG: Đếm phép so sánh giá trị dữ liệu (arr[j] > key) sắp diễn ra
//            if (arr[j] > key) {
//                arr[j + 1] = arr[j];
//                m.swaps++; // <-- QUAN TRỌNG: Đếm hành động dịch chuyển phần tử (ghi nhớ)
//                j--;
//            }
//            else { break; } // Thoát sớm nếu đã tìm thấy điểm dừng hợp lý
//        }
//        arr[j + 1] = key;
//    }
//    return m;
//}
//
//int main() {
//    std::vector<int> original_arr(100);
//    std::mt19937 rng(42); // Khởi tạo seed cố định để mảng tạo ra luôn giống nhau giữa các thuật toán
//    for (int i = 0; i < 100; ++i) original_arr[i] = rng() % 500;
//
//    auto b = bubbleSortMetric(original_arr);
//    auto s = selectionSortMetric(original_arr);
//    auto ins = insertionSortMetric(original_arr);
//
//    // In định dạng bảng ra màn hình console
//    std::cout << std::left << std::setw(18) << "Thuat toan" << " | " << std::setw(15) << "So phep so sanh" << " | " << "So phep hoan vi\n";
//    std::cout << std::string(55, '-') << "\n";
//    std::cout << std::setw(18) << "Bubble Sort" << " | " << std::setw(15) << b.comps << " | " << b.swaps << "\n";
//    std::cout << std::setw(18) << "Selection Sort" << " | " << std::setw(15) << s.comps << " | " << s.swaps << "\n";
//    std::cout << std::setw(18) << "Insertion Sort" << " | " << std::setw(15) << ins.comps << " | " << ins.swaps << "\n";
//    return 0;
//}
//
//
//
//
//
////Bài 3: Đo thời gian chạy Best / Worst / Average Case
////Input : Mảng lớn quy mô 10.000 phần tử được thiết lập theo 3 trạng thái : tăng dần(Best), giảm dần(Worst), xáo trộn(Average).
////
////Output : Thời gian thực thi(mili - giây) của từng kịch bản in trực tiếp ra màn hình.
//#include <iostream>
//#include <vector>
//#include <chrono> // <-- QUAN TRỌNG: Thư viện chuẩn C++ dùng để tính toán thời gian thực thi
//#include <numeric>
//#include <algorithm>
//
//// Giả lập thuật toán Bubble Sort có tối ưu cờ hiệu (Swapped flag)
//void bubbleSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        bool swapped = false; // <-- QUAN TRỌNG: Cờ kiểm tra xem vòng này có phát sinh hoán vị không
//        for (int j = 0; j < n - i - 1; ++j) {
//            if (arr[j] > arr[j + 1]) { std::swap(arr[j], arr[j + 1]); swapped = true; }
//        }
//        if (!swapped) break; // <-- QUAN TRỌNG: Nếu không có hoán vị -> mảng đã xếp xong, dừng luôn (Tối ưu Best case)
//    }
//}
//
//void selectionSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 0; i < n - 1; ++i) {
//        int m_idx = i;
//        for (int j = i + 1; j < n; ++j) if (arr[j] < arr[m_idx]) m_idx = j;
//        std::swap(arr[i], arr[m_idx]);
//    }
//}
//
//void insertionSort(std::vector<int>& arr) {
//    int n = arr.size();
//    for (int i = 1; i < n; ++i) {
//        int key = arr[i]; int j = i - 1;
//        while (j >= 0 && arr[j] > key) { arr[j + 1] = arr[j]; j--; }
//        arr[j + 1] = key;
//    }
//}
//
//int main() {
//    int n = 10000;
//    std::vector<int> sorted(n), reverse(n), random(n);
//    std::iota(sorted.begin(), sorted.end(), 0); // Sinh mảng tăng dần liên tục: 0, 1, 2...
//    reverse = sorted; std::reverse(reverse.begin(), reverse.end()); // Sinh mảng giảm dần
//    random = sorted; std::random_shuffle(random.begin(), random.end()); // Sinh mảng xáo trộn ngẫu nhiên
//
//    // Cấu trúc Lambda function giúp đo thời gian nhanh gọn gọn gàng
//    auto measureTime = [](auto sortFunc, std::vector<int> arr, const std::string& label) {
//        auto start = std::chrono::high_resolution_clock::now(); // <-- QUAN TRỌNG: Bắt đầu bấm giờ
//        sortFunc(arr);
//        auto end = std::chrono::high_resolution_clock::now();   // <-- QUAN TRỌNG: Kết thúc dừng giờ
//        double ms = std::chrono::duration<double, std::milli>(end - start).count(); // Đổi khoảng thời gian sang mili-giây
//        std::cout << label << ": " << ms << " ms\n";
//        };
//
//    std::cout << "[--- BEST CASE (Mang da tang dan) ---]\n";
//    measureTime(bubbleSort, sorted, "Bubble"); measureTime(selectionSort, sorted, "Selection"); measureTime(insertionSort, sorted, "Insertion");
//
//    std::cout << "\n[--- WORST CASE (Mang nguoc chieu) ---]\n";
//    measureTime(bubbleSort, reverse, "Bubble"); measureTime(selectionSort, reverse, "Selection"); measureTime(insertionSort, reverse, "Insertion");
//
//    std::cout << "\n[--- AVERAGE CASE (Mang ngau nhien) ---]\n";
//    measureTime(bubbleSort, random, "Bubble"); measureTime(selectionSort, random, "Selection"); measureTime(insertionSort, random, "Insertion");
//    return 0;
//}
//
//
//
//
////Bài 4: 🔥 Dự Án Mini — Smart Search Engine
////Input : Cơ sở dữ liệu danh bạ tĩnh.Từ khóa tìm kiếm chuỗi mờ(ví dụ : "Minh", hoặc gõ sai hẳn thành "Manh"), hoặc SĐT chính xác("0923456789").
////Output : Danh sách các contact thỏa mãn chuỗi con(nếu tìm theo tên), gợi ý 3 người gần đúng nhất bằng thuật toán so khớp khoảng cách Levenshtein(nếu gõ sai không tìm thấy ai), hoặc in ra người sở hữu SĐT.
//// Kèm thống kê thời gian thực hiện.
//#include <iostream>
//#include <vector>
//#include <string>
//#include <algorithm>
//#include <chrono>
//#include <iomanip>
//
//struct Contact { std::string name; std::string phone; };
//
//// Hàm phụ: chuyển chuỗi sang chữ thường (để tìm kiếm không phân biệt HOA/thường)
//std::string toLower(std::string s) {
//    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
//    return s;
//}
//
//// THUẬT TOÁN QUAN TRỌNG: Tính khoảng cách Levenshtein giữa 2 chuỗi để tạo tính năng gợi ý thông minh
//int getLevenshteinDistance(const std::string& s1, const std::string& s2) {
//    std::string str1 = toLower(s1); std::string str2 = toLower(s2);
//    int m = str1.size(), n = str2.size();
//    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));
//
//    for (int i = 0; i <= m; i++) dp[i][0] = i;
//    for (int j = 0; j <= n; j++) dp[0][j] = j;
//
//    for (int i = 1; i <= m; i++) {
//        for (int j = 1; j <= n; j++) {
//            if (str1[i - 1] == str2[j - 1]) {
//                dp[i][j] = dp[i - 1][j - 1]; // Ký tự giống nhau, không tốn chi phí đổi
//            }
//            else {
//                dp[i][j] = 1 + std::min({ dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1] }); // Tối ưu giữa Xóa, Chèn, Thay thế
//            }
//        }
//    }
//    return dp[m][n]; // Trả về số bước sửa đổi tối thiểu để chuỗi này biến thành chuỗi kia
//}
//
//class SmartSearchEngine {
//private:
//    std::vector<Contact> contacts;
//    std::vector<Contact> contacts_sorted_by_phone;
//
//public:
//    SmartSearchEngine(const std::vector<Contact>& list) : contacts(list) {
//        contacts_sorted_by_phone = list;
//        // <-- QUAN TRỌNG: Ép buộc sắp xếp danh sách phụ theo Phone ngay khi khởi tạo để chuẩn bị cho Binary Search
//        std::sort(contacts_sorted_by_phone.begin(), contacts_sorted_by_phone.end(),
//            [](const Contact& a, const Contact& b) { return a.phone < b.phone; });
//    }
//
//    // TÌM KIẾM THEO TÊN (LINEAR SEARCH MỜ)
//    void searchByName(const std::string& query) {
//        auto start = std::chrono::high_resolution_clock::now();
//        std::vector<Contact> results;
//        int comps = 0;
//        std::string query_lower = toLower(query);
//
//        for (const auto& contact : contacts) {
//            comps++;
//            std::string name_lower = toLower(contact.name);
//            // <-- QUAN TRỌNG: Kỹ thuật tìm kiếm mờ (kiểm tra query có phải là chuỗi con của name hay không)
//            if (name_lower.find(query_lower) != std::string::npos) {
//                results.push_back(contact); // Khớp chuỗi con -> Cho vào danh sách kết quả
//            }
//        }
//        auto end = std::chrono::high_resolution_clock::now();
//        double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
//
//        std::cout << "\n[Ket qua tim kiem ten: '" << query << "']\n";
//        if (!results.empty()) {
//            std::cout << "-> Tim thay " << results.size() << " ket qua:\n";
//            for (size_t i = 0; i < results.size(); ++i) {
//                std::cout << "   " << i + 1 << ". " << std::setw(20) << std::left << results[i].name << " - " << results[i].phone << "\n";
//            }
//        }
//        else {
//            std::cout << "-> Khong tim thay ket qua chinh xac.\n";
//            // <-- QUAN TRỌNG: Cơ chế Fallback thông minh nếu không tìm thấy ai khớp tên
//            std::vector<Contact> suggestions = contacts;
//            // Sắp xếp danh bạ dựa trên độ lệch tên ít nhất so với từ khóa gõ sai
//            std::sort(suggestions.begin(), suggestions.end(), [&](const Contact& a, const Contact& b) {
//                return getLevenshteinDistance(query, a.name) < getLevenshteinDistance(query, b.name);
//                });
//
//            std::cout << "Goi y 3 ten gan giong nhat:\n";
//            for (int i = 0; i < std::min(3, (int)suggestions.size()); ++i) {
//                std::cout << "   " << i + 1 << ". " << std::setw(20) << std::left << suggestions[i].name << " - " << suggestions[i].phone << "\n";
//            }
//        }
//        std::cout << "\033[32m(Da so sanh " << comps << "/" << contacts.size() << " phan tu — " << elapsed_ms << "ms)\033[0m\n";
//    }
//
//    // TÌM KIẾM THEO SĐT (BINARY SEARCH CHÍNH XÁC)
//    void searchByPhone(const std::string& query_phone) {
//        auto start = std::chrono::high_resolution_clock::now();
//        int left = 0, right = contacts_sorted_by_phone.size() - 1;
//        int comps = 0, found_idx = -1;
//
//        while (left <= right) { // <-- QUAN TRỌNG: Thuật toán Binary Search cấu trúc danh bạ đã index
//            comps++;
//            int mid = left + (right - left) / 2;
//            if (contacts_sorted_by_phone[mid].phone == query_phone) { found_idx = mid; break; }
//            else if (contacts_sorted_by_phone[mid].phone < query_phone) left = mid + 1;
//            else right = mid - 1;
//        }
//        auto end = std::chrono::high_resolution_clock::now();
//        double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();
//
//        std::cout << "\n[Ket qua tim kiem SDT: '" << query_phone << "']\n";
//        if (found_idx != -1) {
//            std::cout << "-> Tim thay: " << contacts_sorted_by_phone[found_idx].name << " - " << contacts_sorted_by_phone[found_idx].phone << "\n";
//        }
//        else {
//            std::cout << "-> Khong tim thay SDT nay trong danh ba.\n";
//        }
//        std::cout << "\033[32m(Da so sanh " << comps << "/" << contacts_sorted_by_phone.size() << " phan tu — " << elapsed_ms << "ms)\033[0m\n";
//    }
//};
//
//int main() {
//    std::vector<Contact> database = {
//        {"Nguyen Van Minh", "0901234567"}, {"Tran Thi Minh Anh", "0912345678"},
//        {"Le Minh Tuan", "0923456789"}, {"Pham Hoang Long", "0934567890"},
//        {"Vu Thu Ha", "0945678901"}, {"Nguyen Gia Bao", "0956789012"}
//    };
//    SmartSearchEngine engine(database);
//
//    engine.searchByName("Minh"); // TEST 1: Tìm kiếm mờ có kết quả
//    engine.searchByName("Manh"); // TEST 2: Kích hoạt gợi ý sửa lỗi thông minh
//    engine.searchByPhone("0923456789"); // TEST 3: Tìm nhị phân theo SĐT
//    return 0;
//}