#include <stdio.h>

void give_index(int  *arr  , int size)
{
    int i  =0 ;
    int j =0   ;
    int count  ;



    while( i <=size - 1)
    {
        j =0 ;
        count =0 ;
        while (j <=size-1)
        {
            if (arr[i] > arr[j])
            {
                count++ ;
            }
                j++ ;
        }
            printf("%d\n" , count) ;
        i++ ;
        
    }
}

int main()
{
    int arr [] = {15 , 13 , 16 ,88 ,89 , 1} ;
    give_index(arr , sizeof(arr)/sizeof(int)) ;
}