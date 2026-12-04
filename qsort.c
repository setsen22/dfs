#include "my_qsort.h"

/*
  quicksort эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
*/
#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;  // Random seed 1 удаа эхлүүлнэ

/*
  Оруулан эрэмбэлэх функц.
  [lo, hi] завсрах тоонуудыг оруулан эрэмбэлэх аргаар эрэмбэлнэ.
*/
static void insertion_sort(int a[], int lo, int hi)
{
 for (int i = lo + 1; i <= hi; i++) {
        int x = a[i];
        int j = i - 1;

        while (j >= lo && a[j] < x) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = x;
    }        /* Оруулан эрэмбэлэх аргыг хэрэгжүүл */
}

/*
  Хоёр утгыг хооронд солих функц
*/
static void swap(int *a, int *b)
{
        int tmp = *a;
        *a = *b;
        *b = tmp;
}

/*
  [lo, hi] завсрыг санамсаргүйгээр холих функц.
*/
static void random_shuffle(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    int i, j;

    for (i = hi; i > lo; i--) {
        j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/*
  1-pivot хурдан эрэмбэлэх функц.
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
 while (lo < hi) {
        if (hi - lo + 1 <= CUTOFF) {
            insertion_sort(a, lo, hi);
            return;
        }

        int pivot = a[lo];
        int lt = lo;
        int i = lo + 1;
        int gt = hi;

        while (i <= gt) {
            if (a[i] > pivot) {
                lt++;
                swap(&a[lt], &a[i]);
                i++;
            } else if (a[i] < pivot) {
                swap(&a[i], &a[gt]);
                gt--;
            } else {
                i++;
            }
        }

        if (lt - lo < hi - gt) {
            _single_pivot_qsort(a, lo, lt - 1);
            lo = gt + 1;
        } else {
            _single_pivot_qsort(a, gt + 1, hi);
            hi = lt - 1;
        }
    }        /* Энд quicksort хэрэгжүүл */
}

/*
  wrapper function for _single_pivot_qsort
  _single_pivot_qsort-ыг дуудахад ашиглах функц
 */
void single_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _single_pivot_qsort(a, lo, hi);
}

/*
  Dual-pivot хурдан эрэмбэлэх функц
*/
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
     _single_pivot_qsort(a, lo, hi);        /*
          Энд dual-pivot quicksort хэрэгжүүл
        */
	
}
/*
  wrapper function for _dual_pivot_qsort
  _dual_pivot_qsort-ыг дуудахад ашиглах функц
*/
void dual_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _dual_pivot_qsort(a, lo, hi);
}

