// NAME:Jake Ernsting
// KU ID: 3144926
// DATE: 11/12/2025
// PROGRAM: EECS 348 Lab 11 - Matrix operations and calculation
// DESCRIPTION: This program reads two n x n matrices from an input file, puts it into a matrix 
// and prints the matrix. Then it can compute diagonal sums, matrix addition & multiplication,
// and it allows the user to swap rows, columns, or update one spot while keeping an unchanged copy of the original matrix
// INPUT: Input file of matrix size and values
// OUTPUT: Outputs a sum and product, main and secondary diagonal sum, and swapped rows, columns, and updated spots while reprinting orignal matrix
// SOURCES: ChatGPT & VSCode co-pilot 


#include <iostream> // Basic input/output method
#include <fstream>  // File inputs
#include <memory>   // for srd::unique_ptr
#include <iomanip>  // std::setw for pretty printing
#include <stdexcept>    // handle exceptions
#include <string>   // for std::string
#include <cstddef>  // for std::size_t


// defines a small square matrix typ amd stores data in an array
template <typename T = int>
class Matrix {
private:
    std::size_t n_;               // matrix dimension (n x n)
    std::unique_ptr<T[]> data_;   // row-first storage: index = row*n_ + col

    // define a width so numbers line up in columns
    int cellWidth() const {
        int w = 1;  // minimum width is 1
        for (std::size_t i = 0; i < n_ * n_; ++i) {     // check every element
            long long v = static_cast<long long>(data_[i]);
            int digits = (v == 0) ? 1 : 0;          // 0 has 1 digit
            if (v < 0) { digits++; v = -v; }        // count minus signs
            while (v > 0) { digits++; v /= 10; }    // count base-10 digits
            if (digits > w) w = digits;             // use largest width
        }
        return w;   // return width
    }


public:
    Matrix() : n_(0), data_(nullptr) {}  // start as empty 0x0 matrix

    explicit Matrix(std::size_t n)  // make an n×n matrix
        : n_(n), data_(std::make_unique<T[]>(n * n)) {
        for (std::size_t i = 0; i < n_ * n_; ++i)
            data_[i] = T{};  // initialize all cells with 0
    }

    std::size_t size() const { return n_; }  // use the dimension

    // check for mutable elements, if out of range dont use
    T& at(std::size_t row, std::size_t col) {
        if (row >= n_ || col >= n_)
            throw std::out_of_range("Matrix index is out of range");
        return data_[row * n_ + col];  // convert (r,c) to a 2d index
    }

    // check for element access
    const T& at(std::size_t row, std::size_t col) const {
        if (row >= n_ || col >= n_)
            throw std::out_of_range("Matrix index is out of range");
        return data_[row * n_ + col];
    }

    // read n*n values from any input
    void readFrom(std::istream& in) {
        for (std::size_t i = 0; i < n_; ++i) {   // read each row
            for (std::size_t j = 0; j < n_; ++j) {  // read each column
                T x;                  // temporary input 
                if (!(in >> x))       // stop if input fails
                    throw std::runtime_error("Failed to read matrix");
                at(i, j) = x;  // store into data into (i,j)
            }
        }
    }


    // add up the main diagonal 
    long long mainDiagSum() const {
        long long s = 0;
        for (std::size_t i = 0; i < n_; ++i)
            s += at(i, i);  // find sum by (0,0),(1,1)
        return s;
    }


    // add up secondary diagonal
    long long scndDiagSum() const {
        long long s = 0;
        for (std::size_t i = 0; i < n_; ++i)
            s += at(i, n_ - 1 - i);   // find sum by (0,n-1),(1,n-2)
        return s;
    }


    // swap two rows in-place. If out of range or same row just ignore
    void swapRows(std::size_t row1, std::size_t row2) {
        if (row1 >= n_ || row2 >= n_) return;    // if invalid indices just do nothing
        if (row1 == row2) return;                // if in same row theres nothing to swap
        for (std::size_t j = 0; j < n_; ++j) {   // traverse across columns
            T tmp = at(row1, j);
            at(row1, j) = at(row2, j);
            at(row2, j) = tmp;
        }
    }
  
    
    // swap two columns in-place. If out of range or same row just ignore
    void swapCols(std::size_t col1, std::size_t col2) {
        if (col1 >= n_ || col2 >= n_) return;   // same as rows but columns
        if (col1 == col2) return;               // ^^
        for (std::size_t i = 0; i < n_; ++i) {  // traverse down rows
            T tmp = at(i, col1);
            at(i, col1) = at(i, col2);
            at(i, col2) = tmp;
        }
    }


    // change a single cell if the row & column is valid
    void updateSpot(std::size_t row, std::size_t col, T value) {
        if (row >= n_ || col >= n_) return;   // ignore bad indices
        at(row, col) = value;                 // write the new value
    }


    // element matrix addition using operators
    Matrix operator+(const Matrix& other) const {
        if (n_ != other.n_) // error check
            throw std::runtime_error("Matrix sizes do not match for addition");
        Matrix result(n_);   // make the result matrix
        for (std::size_t i = 0; i < n_ * n_; ++i)
            result.data_[i] = data_[i] + other.data_[i];    // add each cell
        return result;   // return the sum
    }


    // matrix multiplication
    Matrix operator*(const Matrix& other) const {
        if (n_ != other.n_) // error check
            throw std::runtime_error("Matrix sizes do not match for multiplication");
        Matrix result(n_);   // make result matrix
        for (std::size_t i = 0; i < n_; ++i) {      // row of A
            for (std::size_t j = 0; j < n_; ++j) {  // col of B
                long long sum = 0;     // avoid overflow
                for (std::size_t k = 0; k < n_; ++k)    // dot product with row & col
                    sum += static_cast<long long>(at(i, k))
                         * static_cast<long long>(other.at(k, j));
                result.at(i, j) = static_cast<T>(sum);  // cast back to T
            }
        }
        return result;   // return the product
    }

    // print the matrix with formatted columns
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m) {
        int w = m.cellWidth();   // width for each cell
        for (std::size_t i = 0; i < m.n_; ++i) {   // format for each row
            for (std::size_t j = 0; j < m.n_; ++j) {   // format for each column
                os << std::setw(w) << m.at(i, j);      // print one cell
                if (j + 1 < m.n_) os << " ";    // add a space between cells
            }
            os << "\n";  // newline after each row
        }
        return os;
    }
};


// return copy with two rows swapped while keeping original matrix
template <typename T = int>
Matrix<T> Rowswap(const Matrix<T>& m, std::size_t row1 = 0, std::size_t row2 = 1) {
    Matrix<T> out(m.size());   // locate target matrix
    for (std::size_t i = 0; i < m.size(); ++i)  // copy all cells in matrix
        for (std::size_t j = 0; j < m.size(); ++j)
            out.at(i, j) = m.at(i, j);
    if (row1 < m.size() && row2 < m.size() && row1 != row2) {
        for (std::size_t j = 0; j < m.size(); ++j) {   // swap rows in the copy
            auto tmp = out.at(row1, j);
            out.at(row1, j) = out.at(row2, j);
            out.at(row2, j) = tmp;
        }
    }
    return out;  // return the copy matrix
}


// return copy with two columns swapped while keeping original matrix
template <typename T = int>
Matrix<T> Columnswap(const Matrix<T>& m, std::size_t col1 = 0, std::size_t col2 = 1) {
    Matrix<T> out(m.size());        // same as row swap
    for (std::size_t i = 0; i < m.size(); ++i)
        for (std::size_t j = 0; j < m.size(); ++j)
            out.at(i, j) = m.at(i, j);
    if (col1 < m.size() && col2 < m.size() && col1 != col2) {
        for (std::size_t i = 0; i < m.size(); ++i) {    // swap columns in the copy
            auto tmp = out.at(i, col1);
            out.at(i, col1) = out.at(i, col2);
            out.at(i, col2) = tmp;
        }
    }
    return out; // return copy matrix
}


// return copy with single row & column set to a new value while keeping orginal matrix
template <typename T = int>
Matrix<T> Spotupdate(const Matrix<T>& m, std::size_t row = 0, std::size_t col = 0, T value = static_cast<T>(100)) {
    Matrix<T> out(m.size());    // same as row/column swap
    for (std::size_t i = 0; i < m.size(); ++i)
        for (std::size_t j = 0; j < m.size(); ++j)
            out.at(i, j) = m.at(i, j);
    if (row < m.size() && col < m.size())
        out.at(row, col) = value;    // write only if in range value is in range
    return out; // return copy matrix
}


// return A and B together after file read
struct InputPair {
    Matrix<int> A;   // first matrix
    Matrix<int> B;   // second matrix
};


// read dimensions and then A and B from the provided file
InputPair readMatrices(const std::string& filename) {
    std::ifstream fin(filename);    // open file
    if (!fin) throw std::runtime_error("Cannot open input file: " + filename);

    std::size_t N;
    if (!(fin >> N))   // first line in input file is dimension number n x n
        throw std::runtime_error("Failed to read");

    Matrix<int> A(N), B(N);  // make A and B matrices
    A.readFrom(fin);         // read A's values
    B.readFrom(fin);         // read B's values
    return { std::move(A), std::move(B) };   // return both matrices
}


int main(int argc, char* argv[]) {
    // expect file as the first command line argument
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Ex: " << argv[0] << " Test.txt\n";
        return 1;
    }
    
    try {
        auto [A, B] = readMatrices(argv[1]); // load matrices A and B
        std::cout << "Matrix size N = " << A.size() << " x " << A.size() << "\n\n";

        // display matrices with neat spacing
        std::cout << "Matrix A:\n" << A;
        std::cout << "\nMatrix B:\n" << B << "\n";

        // display addition and multiplication results
        std::cout << "A + B:\n" << (A + B) << "\n";
        std::cout << "A * B:\n" << (A * B) << "\n";

        // display diagonal sums for both matrices
        std::cout << "Sum of A main diagonal = " << A.mainDiagSum() << '\n';
        std::cout << "Sum of A secondary diagonal = " << A.scndDiagSum() << '\n';
        std::cout << "Sum of B main diagonal = " << B.mainDiagSum() << '\n';
        std::cout << "Sum of B secondary diagonal = " << B.scndDiagSum() << "\n\n";

        // show operations without changing A or B
        std::cout << "swapRows(A) // r1=0, r2=1:\n" << Rowswap(A) << '\n';
        std::cout << "swapRows(A, 1, 3):\n" << Rowswap(A, 1, 3) << '\n';

        std::cout << "swapCols(B)  // c1=0, c2=1:\n" << Columnswap(B) << '\n';
        std::cout << "swapCols(B, 0, " << (B.size() > 0 ? B.size()-1 : 0) << "):\n"
                  << Columnswap(B, 0, (B.size() > 0 ? B.size()-1 : 0)) << '\n';
        
        std::cout << "updateCell(A)  // r=0,c=0,val=100:\n" << Spotupdate(A) << '\n';
        if (A.size() >= 2)
            std::cout << "updateCell(A, 1, 2, 999):\n" << Spotupdate(A, 1, 2, 999) << '\n';

        // print A and B again to show the unchanged
        std::cout << "Original A:\n" << A << '\n';
        std::cout << "Original B:\n" << B << '\n';

    } catch (const std::exception& ex) {
        std::cerr << "[Error]" << ex.what() << "\n";     // print error message
        return 2;   // nonzero exit means failure
    }
    return 0;    // zero exit means success
}








