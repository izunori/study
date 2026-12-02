#include<iostream>
#include<functional>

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

// \mu : Cont^2 -> Cont
template<typename T, typename R>
Cont<T, R> mu(Cont<Cont<T, R>, R> f) {
    return [f](Hom<T, R> g) -> Cont<T, R> {
        return f(eta(g));
    };
}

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

template<typename A, typename B, typename C, typename D>
Hom<A, Hom<Hom<B, C>, D>> mac(Hom<Hom<Hom<A, B>, C>, D> f) {
    return [&f](A x) {
        return [x, &f](Hom<B, C> g) {
            Hom<Hom<A, B>, C> h = [x, &g, &f](Hom<A, B> k) {return g(k(x));};
            return f(h);
        };
    };
}

// 通常の階乗関数: int -> int
int fact(int n) {
    if (n == 0) {
        return 1;
    } else {
        return fact(n - 1) * n;
    }
}

// 継続を返す階乗関数: int ( -> Cont(int) ) -> Cont(int)
template<typename R>
Hom<int, Cont<int, R>> factCont = [](int n) {
    return cont<int, int, R>(fact)(eta<int, R>(n));
};

int main() {

    Hom<int, int> id = [](int x) {return x;};
    Hom<int, void> printPlus1 = [](int x) {std::cout << x + 1 << std::endl; return;};

    std::cout << factCont<int>(5)(id) << std::endl; // -> 120
    factCont<void>(5)(printPlus1); // -> 121

    return 0;
}
