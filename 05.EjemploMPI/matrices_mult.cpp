#include <mpi.h>
#include <fmt/core.h>
#include <vector>

#define MATRIX_DIM 20
//REALIZAR UNA MULTIPLICACION GENERICA CON CUALQUIER DIMENSION DE MATRIZ Y VECTOR, PARA ELLO SE DEBE ENVIAR LA DIMENSION DE LA MATRIZ Y DEL VECTOR A CADA PROCESO
//IMPLEMENTACION SERIALES, SIMD, OPENMP(SIN FOR PARALELA) Y MPI 
void inicializar(std::vector<double>& A, std::vector<double>& b){
    //inicializar matriz A
        for(int i=0; i<MATRIX_DIM; i++){
            for(int j= 0;j<MATRIX_DIM;j++){
                int index = i * MATRIX_DIM + j;
                A[index] = i;
            }
        }

        for(int i=0; i<MATRIX_DIM; i++){
            b[i] = i;
        }
}

void imprimir_matriz(const std::vector<double>& A, int rows, int cols){
    for(int i= 0; i<rows; i++){
        for(int j= 0;j<cols;j++){
            int index = i * cols + j;
            fmt::print("{} ", A[index]);
        }
        fmt::print("\n");
    }
}

void multiplicar_matriz_vector(const std::vector<double>& A, const std::vector<double>& b, std::vector<double>& x, int rows, int cols) {
    for(int i=0; i<rows; i++){
        x[i] = 0;
        for(int j=0; j<cols; j++){
            int index = i * cols + j;
            x[i] += A[index] * b[j];
        }
    }
}

int main(int argc, char **argv){
    MPI_Init(&argc, &argv);

    int rank, nprocs;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    if(rank == 0) {
        //[fila1, fila2, fila3, fila4, fila5,..., fila25]
        std::vector<double> A(MATRIX_DIM * MATRIX_DIM);
        std::vector<double> b(MATRIX_DIM);
        std::vector<double> x(MATRIX_DIM);
        
        inicializar(A, b);
        
        int rows_per_rank = MATRIX_DIM / nprocs; // 20 / 4 = 5    

        fmt::print("MATRIX DIM: {}x{}  rows_per_rank: {}  rank: {}\n", MATRIX_DIM, MATRIX_DIM, rows_per_rank, rank);

        //envia matriz A
        const double* buffer = A.data();

        for(int i=1;i<nprocs;i++){
            std::vector<int> data = {MATRIX_DIM, rows_per_rank};

            MPI_Send(
                data.data(),                        //buffer
                2,                                  //count
                MPI_INT,                            //datatype
                i,                                  //destino
                0,                                  //tag
                MPI_COMM_WORLD                      //communicator
            );

            MPI_Send(
                &buffer[i*rows_per_rank*MATRIX_DIM], //buffer
                rows_per_rank*MATRIX_DIM,           //count
                MPI_DOUBLE,                         //datatype
                i,                                  //destino
                0,                                  //tag
                MPI_COMM_WORLD                      //communicator
            );

            MPI_Send(
                b.data(),                           //buffer
                MATRIX_DIM,                         //count
                MPI_DOUBLE,                         //datatype
                i,                                  //destino
                0,                                  //tag
                MPI_COMM_WORLD                      //communicator
            );

            std::vector<double> x_local(rows_per_rank);
            multiplicar_matriz_vector(A,b,x_local,rows_per_rank,MATRIX_DIM);

            
        }
    }else{
        // Recibe la porción de la matriz A asignada a este proceso
        fmt::print("Rank {} recibiendo datos...\n", rank);
        std::vector<int> data(2);
        MPI_Recv(
            data.data(),                        //buffer
            2,                                  //count
            MPI_INT,                            //datatype
            0,                                  //source
            0,                                  //tag
            MPI_COMM_WORLD,                     //communicator
            MPI_STATUS_IGNORE                   //status
        );
        int matrix_dim = data[0];
        int rows_per_rank = data[1];

        std::vector<double> A_local(rows_per_rank * MATRIX_DIM); // 5 filas por rank
        MPI_Recv(
            A_local.data(),                     //buffer
            rows_per_rank*MATRIX_DIM,           //count
            MPI_DOUBLE,                         //datatype
            0,                                  //source
            MPI_ANY_TAG,                        //tag
            MPI_COMM_WORLD,                     //communicator
            MPI_STATUS_IGNORE                   //status
        );

        std::vector<double> b(MATRIX_DIM);
        MPI_Recv(
            b.data(),                           //buffer
            MATRIX_DIM,                         //count
            MPI_DOUBLE,                         //datatype
            0,                                  //source
            MPI_ANY_TAG,                        //tag
            MPI_COMM_WORLD,                     //communicator
            MPI_STATUS_IGNORE                   //status
        );

        if(rank==1){
            fmt::print("Rank {} datos recibidos:\n", rank);
            imprimir_matriz(A_local, rows_per_rank, MATRIX_DIM);
        }

        std::vector<double> x_local(rows_per_rank);
        multiplicar_matriz_vector(A_local,b,x_local,rows_per_rank,matrix_dim);

        imprimir_matriz(x_local, rows_per_rank, 1);

        // Enviar el resultado parcial al proceso 0
        MPI_Send(
            x_local.data(),                     //buffer
            rows_per_rank,                      //count
            MPI_DOUBLE,                         //datatype
            0,                                  //destino
            0,                                  //tag
            MPI_COMM_WORLD                      //communicator
        );

        // Recibir el resultado final en el proceso 0
        for(int i=1;i<nprocs;i++){
            int delta = i * rows_per_rank;
            MPI_Recv(
                &x[delta],                          //buffer
                rows_per_rank,                      //count
                MPI_DOUBLE,                         //datatype
                i,                                  //source       
                MPI_ANY_TAG,                        //tag
                MPI_COMM_WORLD,                     //communicator
                MPI_STATUS_IGNORE                   //status
            );
        }
        fmt::print("Resultado final:\n");
        imprimir_matriz(x, MATRIX_DIM, 1);

    }
    MPI_Finalize();    
    return 0;

}
