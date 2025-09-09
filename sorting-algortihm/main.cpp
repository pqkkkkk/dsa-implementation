#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
using namespace std;



void merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> left_arr(n1);
    vector<int> right_arr(n2);
    int i = 0;
    int j = 0;
    int k = left;

    for (int i = 0;i < n1;i++)
    {
        left_arr[i] = arr[left + i];
    }

    for (int i = 0;i < n2;i++)
    {
        right_arr[i] = arr[mid + 1 + i];
    }

    while (i < n1 && j < n2)
    {
        if (left_arr[i] <= right_arr[j])
        {
            arr[k] = left_arr[i];
            i++;
        }
        else {
            arr[k] = right_arr[j];
            j++;
        }
        k++;

    }

    while (i < n1)
    {
        arr[k] = left_arr[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = right_arr[j];
        j++;
        k++;
    }

}
void mergeSort(vector<int>& arr, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}
int partition(vector<int>& arr, int left, int right)
{
    int pivot = arr[right];
    int i = left - 1;

    for (int j = left;j <= right-1;j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[right]);
    return i + 1;
}
void quickSort(vector<int>& arr, int left, int right)
{
    if (left < right)
    {
        int mid = partition(arr, left, right);
        quickSort(arr, left, mid - 1);
        quickSort(arr, mid + 1, right);
    }
}
int findMax(vector<int> a, int n)
{
    int res = 0;
    for (int i = 0;i < n;i++)
    {
        if (a[i] > res)
        {
            res = a[i];
        }
    }

    return res;
}
void radixSort(vector<int>& a, int n)
{
    int max = findMax(a, n);
    int exp = 1;
    vector<int> output(n);

    while (max / exp > 0)
    {
        
        int count[10] = { 0 };

        for (int i = 0;i < n;i++)
        {
            count[(a[i]/exp) % 10]++;
        }

        for (int i = 1;i < 10;i++)
        {
            count[i] += count[i - 1];
        }

        for (int i = n - 1;i >= 0;i--)
        {
            output[count[(a[i] / exp) % 10] - 1] = a[i];
            count[(a[i] / exp) % 10]--;
        }

        for (int i = 0;i < n;i++)
        {
            a[i] = output[i];
        }

        exp *= 10;
    }
}
void heapify(vector<int>& a, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && a[left] > a[largest])
    {
        largest = left;
    }
    
    if (right < n && a[right] > a[largest])
    {
        largest = right;
    }

    if (largest != i)
    {
        swap(a[largest], a[i]);
        heapify(a, n, largest);
    }
}
void heapSort(vector<int>& a,int n)
{
    for (int i = n / 2 - 1;i >= 0;i--)
    {
        heapify(a, n, i);
    }

    for (int i = n - 1;i >= 0;i--)
    {
        swap(a[i], a[0]);
        heapify(a, i, 0);
    }
}
void shakerSort(vector<int>& a, int n)
{
    /************** Ý tưởng thuật toán ********************
    Dựa trên ý tưởng thuật toán Bubble sort với 2 bước chính
    1. Duyệt mảng từ trái sang phải, sau khi duyệt mảng thì số lớn nhất trong những phần tử đã duyệt sẽ được đặt vào đúng vị trí
    2.Duyệt mảng theo hướng ngược lại, bắt đầu từ phần tử trước phần tử đã được sắp xếp ở bước 1,
      sau khi duyệt mảng thì số nhỏ nhất trong những phần tử đã duyệt sẽ được đặt đúng vị trí
    */
    bool swapped = true;
    int start = 0;
    int end = n - 1;

    while (swapped)
    {
        
        swapped = false; // cờ hiệu để xác định mảng đã được sắp xếp hay chưa
        //Bước 1
        for (int i = start;i < end;i++)
        {
            if (a[i] > a[i + 1])
            {
                swap(a[i], a[i + 1]);
                swapped = true;
            }
        }

        // Nếu không có lần nào cần đổi giá trị trong vòng lặp trên thì tức là mảng đã được sắp xếp
        if (!swapped)
            break;

        swapped = false;
        // di chuyển vị trí cuối cùng sang trái 1 đơn vị,
        // vì vị trí cuối cùng là vị trí của phần tử đã được đặt đúng vị trí
        end--;

        // Bước 2
        for (int i = end - 1;i >= start;i--)
        {
            if (a[i] > a[i + 1])
            {
                swap(a[i], a[i + 1]);
                swapped = true;
            }
        }

        start++;
    }
}
void shellSort(std::vector<int>& arr) {
    /************** Ý tưởng thuật toán ********
    * Dựa trên sự cải thiện của thuật toán sắp xếp chèn
    * Nó sắp xếp các phần tử cách xa nhau trước, rồi dần dần giảm khoảng cách giữa các phần tử
    */
    int n = arr.size();

    for (int gap = n / 2; gap > 0; gap /= 2) {
        // Áp dụng thuật toán Insertion Sort cho từng khoảng cách
        for (int i = gap; i < n; ++i) {
            int temp = arr[i];
            int j;

            // Di chuyển các phần tử có giá trị lớn hơn temp về phía sau
            // trong khoảng cách gap
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            // Đặt temp vào vị trí đúng trong khoảng cách gap
            arr[j] = temp;
        }
    }
}
void countingSort(vector<int>& arr) {
    /*******Ý tưởng thuật toán************
    * Đếm tần suất xuất hiện của mỗi giá trị riêng biệt trong bộ dữ liệu
    * và sử dụng thông tin đó để đặt các phần tử vào đúng vị trí
    */
    int n = arr.size();

    // Tìm giá trị lớn nhất của mảng để quyết định kích thước của mảng đếm
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    vector<int> count(max + 1, 0); // Mảng đếm tần suất xuất hiện của các giá trị riêng biệt

    // Đếm tần suất
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    for (int i = 1; i <= max; i++) {
        count[i] += count[i - 1];
    }

    // Máng kết quả
    vector<int> result(n);
    for (int i = 0; i < n; i++) {
        result[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }
    // Sao chép kết quả vào mảng ban đầu
    for (int i = 0; i < n; i++) {
        arr[i] = result[i];
    }
}
void insertionSort(vector<float>& a, int start, int end) {
    for (int i = start + 1; i <= end; ++i) {
        float key = a[i];
        int j = i - 1;

        while (j >= start && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }

        a[j + 1] = key;
    }
}
void flashSort(vector<float>& a, int n, int& counter) {
    /*Ý tưởng thuạt toán:
    * Ý tưởng chính là chia dữ liệu thành các phân lớp, sắp xếp các phân lớp đó và sau đó tiếp tục
    * quy trình với từng phân lớp con
    */

    const int m = 10; // Giả sử giá trị cho kích thước phân lớp
    // Cấp phát bộ nhớ cho mảng l
    int* l = new int[m];
    // Tìm giá trị lớn nhất và nhỏ nhất của bộ dữ liệu
    int nmin = 0, nmax = 0;

    for (int i = 0; i < n; ++i) {
        if (a[i] < a[nmin]) {
            nmin = i;
        }
        else if (a[i] > a[nmax]) {
            nmax = i;
        }
    }

    // Nếu giá trị nhỏ nhất bằng giá trị lớn nhất thì mảng đó chắc chắn đã được sắp xếp
    if ((a[nmax] == a[nmin]) && (counter == 0)) {
        delete[] l;
        return;
    }
    // Phân lớp

    float c1 = (m - 1.0) / (a[nmax] - a[nmin]);
    float c2 = a[nmin];
    l[0] = -1;

    for (int k = 1; k < m; ++k) {
        l[k] = 0;
    }

    for (int i = 0; i < n; ++i) {
        int k = floor(c1 * (a[i] - c2));
        l[k] += 1;
    }

    for (int k = 1; k < m; ++k) {
        l[k] += l[k - 1];
    }

    float hold = a[nmax];
    a[nmax] = a[0];
    a[0] = hold;

    // Hoán đổi vị trí
    int nmove = 0;
    int j = 0;
    int k = m - 1;

    while (nmove < n) {
        while (j > l[k]) {
            ++j;
            k = floor(c1 * (a[j] - c2));
        }

        float flash = a[j];

        while (j <= l[k]) {
            k = floor(c1 * (flash - c2));
            hold = a[l[k]];
            a[l[k]] = flash;
            l[k]--;
            flash = hold;
            ++nmove;
        }
    }

    // Sắp xếp từng phân lớp nhỏ
    for (int k = 0; k < (m - 1); ++k) {
        insertionSort(a, l[k] + 1, l[k + 1]);
    }

    delete[] l; // Giải phóng bộ nhớ
}

int main()
{
    srand(time(nullptr));
    int n = 0;
    n = rand() % 10;
    vector<int> arr(n);

    for (int i = 0;i < n;i++)
    {
        arr[i] = rand() % 100;
    }

    for (int x : arr) cout << x << " ";
    cout << endl;

    for (int i = 0;i < n-1;i++)
    {
        if (arr[i] % 2 == 0)
        {
            for (int j = i + 1;j < n;j++)
            {
                if (arr[j] % 2 == 0)
                {
                    if (arr[j] < arr[i])
                        swap(arr[i], arr[j]);
                }
            }
        }
        else
        {
            for (int j = i + 1;j < n;j++)
            {
                if (arr[j] % 2 == 1)
                {
                    if (arr[j] > arr[i])
                        swap(arr[i], arr[j]);
                }
            }
        }
    }

    for (int x : arr) cout << x << " ";
    cout << endl;

    return 0;
}