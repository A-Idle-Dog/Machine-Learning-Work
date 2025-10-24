#include<stdio.h>
#include<stdlib.h>
#include<time.h>



void random(int* array, double* array1, int n, double thresold) {
	for (int i = 0; i < n; i++) {
		array[i] = (array1[i] > thresold) ? 1 : 0;
	}
}

void randomProbaility(double* array, int n) {
	for (int i = 0; i < n; i++) {
		array[i] = (double)rand() / RAND_MAX;
	}
}
double aucResult(double* array, int* array0, int n) {
	int tp = 0, fn = 0, fp = 0, tn = 0;
	double prTPR = 0.0, prFPR = 0.0, AUC = 0.0;
	int array1[10];
	double array2[10];
	for (int i = 0; i < n; i++) {
		array2[i] = array[i];
	}
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (array[j] < array[j + 1]) {
				double temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
			}
		}
	}
	for (int i = 0; i < n; i++) {
		double temp = array[i];
		tp = tn = fp = fn = 0;
		for (int j = 0; j < n; j++) {
			array1[j] = (array2[j] > temp) ? 1 : 0;
			if (array1[j] == 1 && array1[j] == array0[j])
			{
				tp++;
			}
			else if (array1[j] == 0 && array1[j] == array0[j])
			{
				tn++;
			}
			else if (array1[j] == 1 && array1[j] != array0[j])
			{
				fp++;
			}
			else if (array1[j] == 0 && array1[j] != array0[j])
			{
				fn++;
			}
		}
		double cuTPR = (double)tp / (tp + fn);
		double cuFPR = (double)fp / (tn + fp);
		AUC += (cuFPR - prFPR) * (prTPR + cuTPR) / 2.0;
		prFPR = cuFPR;
		prTPR = cuTPR;
		

	}
	return AUC;
}



int main() {
	srand((unsigned int)time(NULL));
	int tp = 0, fn = 0, fp = 0, tn = 0, n = 10;
	double threshold = 0.5;
	int arr[10], arr0[10];
	double arr1[10];
	randomProbaility(arr1, n);
	random(arr, arr1, n, threshold);
	for (int i = 0; i < 10; i++) {
		arr0[i] = rand() % 2;
		if (arr[i] == 1 && arr0[i] == arr[i])
		{
			tp++;
		}
		else if (arr[i] == 0 && arr0[i] == arr[i])
		{
			tn++;
		}
		else if (arr[i] == 1 && arr0[i] != arr[i])
		{
			fp++;
		}
		else if (arr[i] == 0 && arr0[i] != arr[i])
		{
			fn++;
		}
	}
	double P = (double)tp / (tp + fp);
	double R = (double)tp / (tp + fn);
	double F1 = 2 * P * R / (P + R);
	double AUC = aucResult(arr1, arr0, 10);
	printf("真实标签：");
	for (int i = 0; i < n; i++) printf("%d ", arr0[i]);
	printf("\n预测标签：");
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\nP=%.2f, R=%.2f, F1=%.2f, AUC=%.2f\n", P, R, F1, AUC);

	return 0;
}

