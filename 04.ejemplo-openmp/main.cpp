#include <fmt/core.h>
#include <fmt/ranges.h>
#include <omp.h>
#include <vector>
#include <map>
#include <algorithm>

int main(int argsc, char** argv){
    fmt::println("-----------Region Serial------------");
    int thread_count = omp_get_num_threads();
    int thread_id = omp_get_thread_num();

    fmt::println("OPENMP");
    fmt::println("Tengo {} hilos y mi id es {}", thread_count,thread_id);

    fmt::println("-----------Region paralela------------");

    #pragma omp parallel
    {
        int thread_count = omp_get_num_threads();
        int thread_id = omp_get_thread_num();

        fmt::println("OPENMP");
        fmt::println("Tengo {} hilos y mi id es {}", thread_count,thread_id);

    }

    fmt::println("-----------Region paralela // hilos 2------------");

    #pragma omp parallel num_threads(2)
    {
        int thread_count = omp_get_num_threads();
        int thread_id = omp_get_thread_num();

        fmt::println("OPENMP");
        fmt::println("Tengo {} hilos y mi id es {}", thread_count,thread_id);

    }

    fmt::println("-----------Region paralela // master thread------------");

    #pragma omp parallel 
    {
        int thread_count = omp_get_num_threads();
        int thread_id = omp_get_thread_num();

        #pragma omp master
        {
            int threads_count = omp_get_num_threads();
            fmt::println("Tengo {} hilos", threads_count);
        }

        #pragma omp barrier
        fmt::println("Mi id es {}",thread_id);

    }

    fmt::println("-----------Region paralela for");
    std::vector<int> datos;

    for(int i=0;i<100;i++){
        datos.push_back(i);
    }
    #pragma omp parallel for num_threads(2)
    for(int i=0;i<datos.size();i++){
        int thread_id = omp_get_thread_num();
        fmt::println("Mi id es {} y datos [{}]", thread_id, datos[i]);
        
    }

    fmt::println("-----------Region paralela for dentro de una regiion paralela");

    #pragma omp parallel num_threads(2)
    {
    #pragma omp for    
    for(int i=0;i<datos.size();i++){
        int thread_id = omp_get_thread_num();
        fmt::println("Mi id es {} y datos [{}]", thread_id, datos[i]);   
    }

    }


    std::map<int,std::vector<int>> datos_map;

    datos_map[0]={};
    datos_map[1]={};

    #pragma omp parallel num_threads(2)
    {
    #pragma omp for    
    for(int i=0;i<datos.size();i++){
        int thread_id = omp_get_thread_num();
     //   fmt::println("Mi id es {} y datos [{}]", thread_id, datos[i]);   
       // datos_map [i].assign(thread_id);
    }

    }
    for(auto it:datos_map){
        fmt::println("datos_map{}",it.first, it.second);
    }

    std::for_each(datos_map.begin(),datos_map.end()){
        [](const std::pair<int,std::vector<int>>& it){
            fmt::println("datos_map[{}] = {}",it.first, it.second);
        }
    }

    return 0;
}
