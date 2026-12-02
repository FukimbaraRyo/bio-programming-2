#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srandom((unsigned)time(NULL));
    const int loop = 65536, N = 65536;
    float x[N], y[N], z[N];

    for (int i=0; i<N; i++) {
        x[i] = (float)random() / RAND_MAX;
        y[i] = (float)random() / RAND_MAX;
    }

    clock_t start = clock();
    for (int i=0; i<loop; i++) {
        for (int j=0; j<N; j++) {
            z[j] = x[j] + y[j];
        }
    }
    clock_t end = clock();
    printf("time: %f\n", (double)(end-start) / CLOCKS_PER_SEC);

    start = clock();
    for (int i=0; i<loop; i++) {
        z[0] = x[0];
        for (int j=1; j<N; j++) {
            z[j] = z[j-1] + x[j];
        }
    }
    end = clock();
    printf("time: %f\n", (double)(end-start) / CLOCKS_PER_SEC);

    return 0;
}

//結果↓
//自動ベクトル化：x[j] + y[j]：time: 0.718612　　z[j-1] + x[j]：time: 4.053423
//自動ベクトル化なし：x[j] + y[j]：time: time: 1.907993　　z[j-1] + x[j]：time: 4.051167
//考察↓
//自動ベクトル化を無効にすると、z[j] = x[j] + y[j] の計算時間は長くなった。この計算では各要素をそれぞれで求められるため、
//自動ベクトル化が有効な場合は、SIMDによって複数のデータをまとめて処理できたと考えられる。一方、z[j] = z[j-1] + x[j] の
//計算時間はほとんど変わらなかった。これは、各計算に直前の結果 z[j-1] が必要で、複数の要素をまとめて処理しにくいためだと考えられる。