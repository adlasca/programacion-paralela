#include<mpi.h>
#include<fmt/core.h>
int main(int argc, char** argv){

    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    fmt::print("rank: {} size: {} \n", rank,size);

    MPI_Finalize;

    return 0;
}
