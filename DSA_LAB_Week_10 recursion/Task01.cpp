
#include <iostream>
using namespace std;

int arraySum(int arr[], int size) {

    if (size == 0) {
        return 0;
    }

    return arr[size - 1] + arraySum(arr, size - 1);
}

int main() {
    int arr[] = { 10, 20, 30, 40, 50 };
    int size = 5;

    cout << "Sum of Array: "
        << arraySum(arr, size);

    return 0;
}
