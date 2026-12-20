
#include <iostream>
using namespace std;

int findLargestIndex(int arr[], int size, int index = 0) {

    if (index == size) {
        return -1;
    }

    int nextIndex = findLargestIndex(arr, size, index + 1);

    if (arr[index] <= 0) {
        return nextIndex;
    }

    if (nextIndex == -1 || arr[index] > arr[nextIndex]) {
        return index;
    }

    return nextIndex;
}

bool subsetSum(int arr[], int size, int target,
    int index, int skipIndex) {

    if (target == 0) {
        return true;
    }

    if (index == size || target < 0) {
        return false;
    }

    if (index == skipIndex) {
        return subsetSum(arr, size, target,
            index + 1, skipIndex);
    }

    bool include = subsetSum(
        arr, size, target - arr[index],
        index + 1, skipIndex
    );

    bool exclude = subsetSum(
        arr, size, target,
        index + 1, skipIndex
    );

    return include || exclude;
}

int magicNumber(int arr[], int size) {

    if (size == 0) {
        return -1;
    }

    int index = findLargestIndex(arr, size);

    if (index == -1) {
        return -1;
    }

    int largest = arr[index];

    if (subsetSum(arr, size, largest, 0, index)) {
        return largest;
    }

    arr[index] = -1;

    return magicNumber(arr, size);
}

int main() {

    int arr[] = { 2, 3, 5, 8, 13 };
    int size = 5;

    cout << "Magic Number: "
        << magicNumber(arr, size);

    return 0;
}
