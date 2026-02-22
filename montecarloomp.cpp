#include<omp.h>
#include<iostream>
#include<random>
#include<chrono>
int main()
{
    long long N=1000000;
    double sum=0.0;
    auto start=std::chrono::high_resolution_clock::now();
    #pragma omp parallel
    {
        std::mt19937 gen(omp_get_thread_num());
        std::uniform_real_distribution<double> dist(0.0,1.0);
        double local_sum=0.0;

        #pragma omp for
        
        for(long long  i=0;i<N;i++)
        {
            double x=dist(gen);
            local_sum+=x*x;

        }

        #pragma omp atomic
        sum+=local_sum;
    }
       auto end=std::chrono::high_resolution_clock::now();


std::chrono::duration<double>duration=end-start;
std::cout<<"Duration"<<duration.count()<<"seconds"<<std::endl;
    std::cout<<" Estimated Integral"<<sum/N<<std::endl;
std::cout<<"Actual Value"<<1.0/3.0<<"\n";

}