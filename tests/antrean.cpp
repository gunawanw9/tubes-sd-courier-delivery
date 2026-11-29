#include "../antrean.hpp"
#include <cassert>

int main() {
    Antrean q;
    assert(!q.pertama() && !q.terakhir());
    q.tambah({90,"Axe","Boots",1});
    assert(q.pertama()==q.terakhir());
    q.tambah({2,"Lina","Staff",3});
    q.tambah({11,"Axe","Boots",1});
    int urutan[]={90,2,11};
    int i=0;
    q.telusuri([&](const Pesanan& p) {
        assert(i<3 && p.id==urutan[i]);
        assert((&p==q.pertama())==(i==0));
        assert((&p==q.terakhir())==(i==2));
        ++i;
    });
    assert(i==3);
    q.keluarkan();
    assert(q.pertama()->id==2 && q.terakhir()->id==11);
    q.keluarkan();
    assert(q.pertama()==q.terakhir() && q.pertama()->id==11);
    q.keluarkan();
    assert(!q.pertama() && !q.terakhir());
    q.tambah({42,"Lina","Staff",3});
    assert(q.pertama()==q.terakhir() && q.terakhir()->id==42);
}
