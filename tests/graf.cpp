#include "../pengiriman.hpp"
#include <cassert>
#include <iostream>

int main() {
    // Pembanding independen: jarak semua pasangan dengan Floyd-Warshall.
    constexpr int N=Peta::lokasi, takAda=99;
    int kasus=0;
    for (int mask=0; mask<(1<<Peta::jumlahJalur); ++mask) {
        Peta p;
        int d[N][N];
        for (int i=0;i<N;++i)
            for (int j=0;j<N;++j) d[i][j]=(i==j ? 0 : takAda);
        for (int i=0;i<Peta::jumlahJalur;++i) {
            auto& e=p.jalur[i];
            e.buka=mask & (1<<i);
            if (e.buka) d[e.a][e.b]=d[e.b][e.a]=1;
        }
        for (int k=0;k<N;++k)
            for (int i=0;i<N;++i)
                for (int j=0;j<N;++j)
                    if (d[i][j]>d[i][k]+d[k][j]) d[i][j]=d[i][k]+d[k][j];
        for (int a=0;a<N;++a) for (int b=0;b<N;++b) {
            int r[N];
            Peta::Jejak j;
            int n=p.cariRuteCourier(a,b,r,&j);
            assert(n==(d[a][b]==takAda ? 0 : d[a][b]+1));
            if (n) assert(r[0]==a && r[n-1]==b);
            assert(j.jumlah>=1 && j.jumlah<=N+1);
            const auto& akhir=j.tahap[j.jumlah-1];
            assert((akhir.parent[b]!=-1)==(n>0));
            for (int i=1;i<n;++i) {
                assert(d[r[i-1]][r[i]]==1);
                assert(akhir.parent[r[i]]==r[i-1]);
            }
            for (int i=1;i<j.jumlah;++i) {
                const auto& lalu=j.tahap[i-1];
                const auto& kini=j.tahap[i];
                assert(lalu.jumlah && kini.aktif==lalu.isi[0]);
                assert(kini.jumlah>=lalu.jumlah-1);
                for (int k=1;k<lalu.jumlah;++k) assert(kini.isi[k-1]==lalu.isi[k]);
            }
            auto kirim=rencanakan(p,a,b,&j);
            assert(kirim.siap()==(d[a][0]!=takAda && d[0][b]!=takAda));
            if (kirim.siap()) assert(kirim.langkah()==d[a][0]+d[0][b]);
            int awal=0;
            for (int i=0;i<j.jumlah;++i) awal+=j.tahap[i].aktif==-1;
            assert(awal==(kirim.n ? 2 : 1));
            ++kasus;
        }
    }
    std::cout << "PASS | " << kasus << " kasus graf, jejak BFS dan rencana pengiriman\n";
}
