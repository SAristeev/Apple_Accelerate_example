#include <iostream>
#include <Accelerate/Accelerate.h>

int main()
{
    // matrix:
    // [5  1  1  1  1]
    // [1  2  0  0  0]
    // [1  0  2  0  0]
    // [1  0  0  2  0]
    // [1  0  0  0  2]

    long columnStarts[] = {0, 5, 7, 9, 11, 13};
    int rowIndices[] = {0, 1, 2, 3, 4, 0, 1, 0, 2, 0, 3, 0, 4};
    double values[] = {5, 1, 1, 1, 1, 1, 2, 1, 2, 1, 2, 1, 2};

    sparse_matrix_double matrix;

    SparseMatrixStructure structure = {
        .rowCount = 5,
        .columnCount = 5,
        .columnStarts = columnStarts,
        .rowIndices = rowIndices,
        .attributes = {
            .kind = SparseOrdinary,
        },
        .blockSize = 1};

    SparseMatrix_Double A = {
        .structure = structure,
        .data = values};

    auto factor = SparseFactor(SparseFactorizationLU, A);

    double b_data[5] = {19, 5, 7, 9, 11};
    double x_data[5] = {0, 0, 0, 0, 0};

    DenseVector_Double b = {
        .count = 5,
        .data = b_data};

    DenseVector_Double x = {
        .count = 5,
        .data = x_data};

    double ans[5] = {1, 2, 3, 4, 5};

    SparseSolve(factor, b, x);

    std::cout << "Solve:\n";
    for (int i = 0; i < 5; ++i)
    {
        std::cout << "x[" << i << "] = " << x.data[i] << " ans[" << i << "] = " << ans[i] << std::endl;
    }

    return 0;
}
