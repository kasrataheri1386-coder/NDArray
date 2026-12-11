#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class NDArray {
private:
    int n;
    int* dims;
    int* strides;
    int total;
    int* data;

    int getOffset(int idx[], int count) {
        if (count != n) {
            throw invalid_argument("Number of indices must be equal to number of dimensions");
        }

        int offset = 0;
        for (int i = 0; i < n; i++) {
            if (idx[i] < 0 || idx[i] >= dims[i]) {
                throw out_of_range("Index out of range in dimension " + to_string(i));
            }
            offset += idx[i] * strides[i];
        }
        return offset;
    }

public:
    NDArray(int count, int d[]) {
        if (count <= 0) {
            throw invalid_argument("Array must have at least one dimension");
        }

        total = 1;
        for (int i = 0; i < count; i++) {
            if (d[i] <= 0) {
                throw invalid_argument("Dimension size must be positive");
            }
            total = total * d[i];
        }

        n = count;
        dims = new int[n];
        strides = new int[n];
        for (int i = 0; i < n; i++) {
            dims[i] = d[i];
        }

        strides[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            strides[i] = strides[i + 1] * dims[i + 1];
        }

        data = new int[total];
        for (int i = 0; i < total; i++) {
            data[i] = 0;
        }
    }

    ~NDArray() {
        delete[] dims;
        delete[] strides;
        delete[] data;
    }

    NDArray(const NDArray&) = delete;
    NDArray& operator=(const NDArray&) = delete;

    void assign(int idx[], int count, int value) {
        int off = getOffset(idx, count);
        data[off] = value;
    }

    int read(int idx[], int count) {
        int off = getOffset(idx, count);
        return data[off];
    }

    void showInfo() {
        cout << "dims: ";
        for (int i = 0; i < n; i++) cout << dims[i] << " ";
        cout << endl << "strides: ";
        for (int i = 0; i < n; i++) cout << strides[i] << " ";
        cout << endl << "total: " << total << endl;
    }

    int showOffset(int idx[], int count) {
        return getOffset(idx, count);
    }
};

int main() {
    try {
        int d[3] = {2, 3, 4};
        NDArray a(3, d);
        a.showInfo();

        int p1[3] = {0, 0, 0};
        int p2[3] = {1, 2, 3};
        int p3[3] = {1, 0, 2};
        int p4[3] = {0, 1, 1};

        a.assign(p1, 3, 5);
        a.assign(p2, 3, 99);
        a.assign(p3, 3, 42);

        cout << "a[0][0][0] = " << a.read(p1, 3) << endl;
        cout << "a[1][2][3] = " << a.read(p2, 3) << endl;
        cout << "a[1][0][2] = " << a.read(p3, 3) << endl;
        cout << "a[0][1][1] = " << a.read(p4, 3) << endl;

        cout << "offset of [1][2][3] = " << a.showOffset(p2, 3) << endl;
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    try {
        int d[2] = {3, 3};
        NDArray b(2, d);
        int p1[2] = {1, 2};
        int p2[2] = {3, 0};
        b.assign(p1, 2, 7);
        cout << "b[1][2] = " << b.read(p1, 2) << endl;
        b.read(p2, 2);
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    try {
        int d[2] = {4, 5};
        NDArray c(2, d);
        int p[1] = {1};
        c.read(p, 1);
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    try {
        int d[3] = {2, 0, 3};
        NDArray e(3, d);
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
