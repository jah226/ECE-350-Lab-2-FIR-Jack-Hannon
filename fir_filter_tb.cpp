//Jack Hannon FIR filter testbench

#include <ap_int.h>

const int n_tap = 16;		//number of taps, size of shift register
const int n_samp = 256;	//number of samples
typedef ap_int<8> data_;			//assume that data will be less than 8 bit
typedef ap_int<16> acc_;			//bit width of accumulator

void fir_filt(data_ in[n_samp], acc_ out[n_samp]);

int main()
{
	//input impulse & look for impulse response in out[] array
	data_ input[n_samp];
	acc_ output[n_samp];
	for (int i = 0; i < n_samp; i++)		//initialize input and output arrays to zero
	{
		input[i] = 0;
		output[i] = 0;
	}
	input[0] = 1; 							//input array will an impulse at index 0
	fir_filt(input, output);
	int k = 0;
	while (k < 16)
	{
		std::cout << "idx: " << k << "  " << "output value: " << output[k] << std::endl;
		k++;
	}
	return 0;
}
