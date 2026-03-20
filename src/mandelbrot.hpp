
#include <vector>
#include <complex>
#include <numeric>
#include <mutex>
#include <thread>

#include "pixel.hpp"
#include "image.hpp"

using std::vector;
using std::thread;
//using std::jthread;

class Mandelbrot {
    Image image;

    int max_iterations = 2048;

public:
    Mandelbrot(int rows, int cols, int max_iterations): image(rows, cols, {255, 255, 255}), max_iterations(max_iterations) { }

    struct cpixel {
        cpixel(int x, int y, Pixel p) : x(x), y(y), p(p) {}
        int x;
        int y;
        Pixel p;
    };

    void compute(int num_threads = 1) {
        //vector<std::jthread> threads;
        vector<std::thread> threads;
        for (int tid = 0; tid < num_threads; ++tid){
            int ystart = tid * (image.height / num_threads);
            int ystop = ystart + (image.height / num_threads);
	        //threads.push_back(std::jthread(render, std::ref(image), num_threads, tid, ystart, ystop, max_iterations));
	        threads.push_back(thread(render, std::ref(image), num_threads, tid, ystart, ystop, max_iterations));
	    }
	for (auto& thread : threads) thread.join();
        return;
    }

    static void render(Image& pixels, int num_threads, int thread_id, int ystart, int ystop, int maxiter){
        unsigned char color = (254*(thread_id+1))/num_threads % 254; // use for your parallel code
        for (int y = 0; y < pixels.height; y++){
            if (y % num_threads == thread_id){
                for (int x = 0; x < pixels.width; x++){
                    double dx = ((double)x / pixels.width - 0.75) * 2.0;
                    double dy = ((double)y / pixels.height - 0.5) * 2.0;
                    std::complex<double> c(dx, dy);
                if (chp(c, maxiter)){
                    pixels[y][x] = {color, color, color};
                }
                }
            }
        }
    }

    void worker(int num_threads, int thread_id, int height, int width)
    {

        unsigned char color = (254*(thread_id+1))/num_threads % 254; // use for your parallel code

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                double dx = ((double)x / width - 0.75) * 2.0;
                double dy = ((double)y / height - 0.5) * 2.0;

                std::complex<double> c(dx, dy);

                if (check_pixel(c)) {
                    image[y][x] = {color, color, color}; // {0, 0, 0} - black for a pixel inside of the mandelbrot set
                }
            }
        }
    }

    // Test if point c belongs to the Mandelbrot set
    static bool chp(std::complex<double> c, int maxiter){
        std::complex<double> z(0, 0);
        for (int i=0; i < maxiter; i++){
            z = z * z + c;
            if (std::abs(z) > 4) return false;
        }
        return true;
    }

    bool check_pixel(std::complex<double> c)
    {
        std::complex<double> z(0, 0);
        for (int i=0; i<max_iterations; ++i) {
            z = z * z + c;
            if ( std::abs(z) > 4 ) return false;
        }

        return true;
    };

    void save_to_ppm(std::string filename){
        image.save_to_ppm(filename);
    }
};