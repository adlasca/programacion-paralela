#include "fractal-simd.h"
#include <complex>
#include <immintrin.h> // vectores
#include "palette.h"
#include <iostream>

extern int max_iteraciones;

std::complex<double> c(-0.7,0.27015);
void julia_simd(
    double x_min,double y_min, double x_max, double y_max, uint32_t width, uint32_t height,uint32_t* pixel_buffer, int max_iteraciones
){

    printf("julia_simd()\n");
    fflush(stdout);

    double dx = (x_max-x_min)/width;
    double dy = (y_max-y_min)/height;


    //8 xmin, el tamanio del vector, 8 * 32(tamanio de un espacio de vector)
    __m256 xmin = _mm256_set1_ps(x_min);
    __m256 ymax = _mm256_set1_ps(y_max);

    __m256 xscale = _mm256_set1_ps(dx);
    __m256 yscale = _mm256_set1_ps(dy);

    __m256 c_real = _mm256_set1_ps(c.real());
    __m256 c_imag = _mm256_set1_ps(c.imag());

    __m256 max_norma = _mm256_set1_ps(4.0f);

    __m256 one = _mm256_set1_ps(1.0f);

    for(int i=0;i<width;i++){
        for(int j = 0; j<height;j+=8){
            __m256 mx = _mm256_set1_ps(i);
            __m256 my = _mm256_setr_ps(j+0,j+1,j+2,j+3,j+4,j+5,j+6,j+7);
            
            //Suma y multiplicacion de los pixeles en x(xmin+(mx*xscale))-> (x0,x1,x2,x3,x4,x5,x6,x7,x8)<-- reales
            __m256 cr =  _mm256_add_ps(xmin, _mm256_mul_ps(mx,xscale));
            //Suma y multiplicacion de los pixeles en y(ymax+(my*yscale))-> (y0,y1,y2,y3,y4,y5,y6,y7,y8)<-- imaginaria
            __m256 ci =  _mm256_sub_ps(ymax, _mm256_mul_ps(my,yscale));

            

            ///verifiar si los 8 complejos estan acotados
            int iter  = 1;
            //iteraciones de 8 
            __m256 mk = _mm256_set1_ps(iter);

            __m256 zr = cr;
            __m256 zi = ci;
            while (iter<max_iteraciones)
            {

                __m256 zr2=_mm256_mul_ps(zr,zr); //x*x
                __m256 zi2=_mm256_mul_ps(zi,zi);//y*y
                
                __m256 zrzi=_mm256_mul_ps(zr,zi); //x*y
                //zr2 - zi2 + c_real
                zr =_mm256_add_ps( _mm256_sub_ps(zr2,zi2),c_real);
                //2*zr*zi+c_imaginario
                zi =_mm256_add_ps( _mm256_add_ps(zrzi,zrzi),c_imag);

                //normas
                zr2 = _mm256_mul_ps(zr,zr);
                zi2 = _mm256_mul_ps(zi,zi);
                __m256 norma2 = _mm256_add_ps(zr2,zi2);

                //Si norma2<4 devuelve 0xFFFFFFFF, si no 0x00000000
                __m256 mask = _mm256_cmp_ps(norma2, max_norma, _CMP_LE_OQ);

                mk = _mm256_add_ps(mk,_mm256_and_ps(mask,one));

                //verificar que mask sean todos 0
                if(_mm256_testz_ps(mask,_mm256_set1_ps(-1))){
                  break;  
                };

                iter++;
            }

            //verificar iteraciones y seleccionar el color
            float d[8];
            _mm256_storeu_ps(d,mk);

            
            for (int it = 0;it<8;it++){
                int index = (j+it)*width+i;

                if(index<width*height){
                    if(d[it]<max_iteraciones){
                        int color_index = (int ) d[it] % PALETTE_SIZE;
                        pixel_buffer[index]= color_ramp[color_index];
                }else{
                    pixel_buffer[index]= 0xFF000000; //negro
                }}
                
            }
            
        }
    }
}
