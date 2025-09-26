
//Jack Hannon ECE 350 FPGA - Lab 2 FIR Filter

//optimized program
#include <ap_int.h>

const int n_tap = 16;				//number of taps, size of shift register
const int n_samp = 256;				//number of samples

typedef ap_int<8> data_;			//assume that data will be less than 8 bit
typedef ap_int<16> acc_;			//bit width of accumulator

void fir_filt(data_ in[n_samp], acc_ out[n_samp])
{
	#pragma HLS INLINE

	#pragma HLS INTERFACE ap_none port = in
	#pragma HLS INTERFACE ap_none port = out
	//#pragma HLS INTERFACE ap_ctrl_none port=return

	ap_int<4> h[n_tap] = {1, 2, 0, -3, 0, 4, -5, 0, 1, -2, 0, -3, 0, 4, -5, 0};		//impulse response
	data_ shift_reg[n_tap];
	for (int i = 0; i < n_tap; ++i)
	{
		#pragma HLS UNROLL
		shift_reg[i] = 0;			//initialize shift register to have all zeros
	}
	for (int j = 0; j < 256; j++)		// go through all of the samples in the input buffer. Value at index zero of in[] will be the first to enter filter
	{
		#pragma HLS PIPELINE
		acc_ acc = 0;
		data_ input = in[j];
		for (int k = n_tap - 1; k > 0; k--)
		{
			#pragma HLS PIPELINE
			shift_reg[k] = shift_reg[k-1];
			acc += h[k] * shift_reg[k];
		}
		shift_reg[0] = input;
		acc += h[0] * shift_reg[0];
		out[j] = acc;
	}
}





/*
//Not Optimized Program
#include <ap_int.h>

const int n_tap = 16;				//number of taps, size of shift register
const int n_samp = 256;				//number of samples

void fir_filt(int in[n_samp], int out[n_samp])
{
	int h[n_tap] = {1, 2, 0, -3, 0, 4, -5, 0, 1, -2, 0, -3, 0, 4, -5, 0};		//impulse response
	int shift_reg[n_tap];
	for (int i = 0; i < n_tap; ++i)
	{
		shift_reg[i] = 0;			//initialize shift register to have all zeros
	}
	for (int j = 0; j < 256; j++)		// go through all of the samples in the input buffer. Value at index zero of in[] will be the first to enter filter
	{
		int acc = 0;
		int input = in[j];
		for (int k = n_tap - 1; k > 0; k--)
		{
			shift_reg[k] = shift_reg[k-1];
			acc += h[k] * shift_reg[k];
		}
		shift_reg[0] = input;
		acc += h[0] * shift_reg[0];
		out[j] = acc;
	}
}*/
