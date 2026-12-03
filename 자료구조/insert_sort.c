#include <stdio.h>

void insertion_sort(int arr[], int n)
{
	int key, j;
	for(int i=1; i<n; i++)
	{
		key = arr[i];
		j = i - 1;
		while(j>=0 && arr[j] > key)
		{
			arr[j+1] = arr[j];
			j--;
		}
		arr[j+1] = key;
	}
}

int main(void)
{
    int arr[5] = {3,5,2,6,1};
    insertion_sort(arr, 5);

    for(int i=0; i<5; i++)
    {
        printf("%d", arr[i]);
    }
	
	return 0;
}