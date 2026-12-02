#include<iostream>
#include<vector>
#include<functional>

// 出力用
void print() { std::cout << std::endl; }

template <class Head, class... Tail>
void print(Head&& head, Tail&&... tail) {
    std::cout << head << ",";
    print(std::forward<Tail>(tail)...);
}
template <typename A>
void vprint(std::vector<A> v, int i) {
    for (int j = i; j < v.size(); j++) std::cout << v.at(j) << ",";
    std::cout << std::endl;
}

template<typename A, typename B>
using Hom = std::function<B(A)>;

template<typename T, typename R>
using Cont = Hom<Hom<T, R>, R>;

// \eta : id -> Cont
template<typename T, typename R>
Cont<T, R> eta(T x) {
    return [x](Hom<T, R> f) -> R {
        return f(x);
    };
}

// \mu : Cont^2 -> Cont は使わないので省略

// f: x -> y => cont(f): Cont(x) -> Cont(y)
template<typename T, typename T2, typename R>
Hom<Cont<T, R>, Cont<T2, R>> cont(Hom<T, T2> f) {
    return [f](Cont<T, R> g) -> Cont<T2, R> {
        return [f, g](Hom<T2, R> h) -> R {
            Hom<T, R> k = [f, h](T x) -> R {
                return h(f(x));
            };
            return g(k);
        };
    };
}

// 簡単のためT=T'
template<typename T, typename R>
Cont<T, R> call_cc(Hom<Hom<T, Cont<T, R>>, Cont<T, R>> f) {
    return [f](Hom<T, R> k) -> R {
        Hom<T, Cont<T, R>> cc = [k](T t) {
            return [k, t](Hom<T, R> x) -> R {
                return k(t);
            };
        };
        return f(cc)(k);
    };
}

template<typename T, typename T2, typename R>
Cont<T, R> call_cc(Hom<Hom<T, Cont<T2, R>>, Cont<T, R>> f) {
    return [f](Hom<T, R> k) -> R {
        Hom<T, Cont<T2, R>> cc = [k](T t) {
            return [k, t](Hom<T2, R> x) -> R {
                return k(t);
            };
        };
        return f(cc)(k);
    };
}

template<typename R>
R reset(Cont<R,R> c){
    return c([](R x){ return x;});
}

template<typename T, typename R>
Cont<T,R> shift(Cont<T,R> f){
    return call_cc<T,R,R>(
            [f](Hom<T, Cont<R,R>> cc) -> Cont<T,R> {
            return [f, cc](Hom<T,R>) -> R {
            return f([cc](T t){
                    return reset<R>(cc(t));
                    });
                };
            }
        );
}

// 掛け算の継続版
Hom<int, int> mul(int n) {
    return [n](int x) {print("mul", n * x); return n * x;};
}

template<typename R>
class Fact {
public:
    Hom<int, Cont<int, R>> save;

    Cont<int, R> calc(int n) {
        print("fact", n);
        if (n == 1) {
            return call_cc<int, R>([this](Hom<int, Cont<int, R>> cc) -> Cont<int, R> {
                this->save = cc;
                return eta<int, R>(1);
            });
        } else {
            return cont<int, int, R>(mul(n))(calc(n - 1));
        };
    }
};

int main() {

    //Hom<int, int> id = [](int x) {return x;};
    //Hom<int, int> plus123 = [](int x) {return x + 123;};

    //Fact<int> fact;
    //print(fact.calc(5)(id)); // 120
    //print(fact.save(10)(plus123)); // 1200
    
    auto choose = shift<bool, int>(
            [](Hom<bool, int> k){
            return k(false) + k(true);
            }
            );

    Cont<int,int> c = [choose](Hom<int,int> k){
        return choose([choose, k](bool x) {
                return choose([x,k](bool y){
                        return k(10*int(x) + int(y));
                        });
                });
    };

    std::cout << reset<int>(c);

    return 0;
}
