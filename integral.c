#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <getopt.h>

double f1(double), f2(double), f3(double);
double df1(double), df2(double), df3(double);

typedef double afunc(double);

double root(afunc *f, afunc *g, afunc *df, afunc *dg,
            double a, double b, double eps1);
double integral(afunc *f, double a, double b, double eps2);

/* счётчик итераций, заполняется в root */
static int iterators;

/* комбинированный метод хорд и касательных
   ищет корень F(x)=0 для F(x)=f(x)-g(x) на [a,b] с точностью eps1
   df/dg — производные f и g */
double root(afunc *f, afunc *g, afunc *df, afunc *dg,
            double a, double b, double eps1)
{
    iterators = 0;
    while (b - a >= eps1) {
        double Fa = f(a) - g(a);
        double Fb = f(b) - g(b);
        double mid = (a + b) / 2.0;
        double Fmid = f(mid) - g(mid);
        double chord = Fa + (Fb - Fa) / (b - a) * (mid - a);
        int up = (Fa < 0);
        int over = (Fmid > chord);
        double fix;
        if ((up && over) || (!up && !over))
            fix = b;
        else
            fix = a;
        double xc = (a * Fb - b * Fa) / (Fb - Fa);
        double xt = fix - (f(fix) - g(fix)) / (df(fix) - dg(fix));
        if (xc < xt) {
            a = xc;
            b = xt;
        } else {
            a = xt;
            b = xc;
        }
        iterators++;
    }
    return (a + b) / 2.0;
}

/* метод прямоугольников с правилом Рунге (p=1/3)
   вычисляет ∫f(x)dx на [a,b] с точностью eps2 */
double integral(afunc *f, double a, double b, double eps2)
{
    int n = 10;
    double In = 0.0, I2n;
    do {
        int k;
        double h = (b - a) / n;
        I2n = 0.0;
        for (k = 0; k < n; k++)
            I2n += f(a + (k + 0.5) * h);
        I2n *= h;
        if (fabs(I2n - In) / 3.0 < eps2)
            return I2n;
        In = I2n;
        n *= 2;
    } while (1);
}

static afunc *get_func(int n)
{
    afunc *arr[] = {f1, f2, f3};
    return arr[n - 1];
}

static afunc *get_dfunc(int n)
{
    afunc *arr[] = {df1, df2, df3};
    return arr[n - 1];
}

static double find_root(afunc *f, afunc *g, afunc *df, afunc *dg,
                        double a, double b)
{
    return root(f, g, df, dg, a, b, 0.0001);
}

static void test_root(char *arg)
{
    int f1n, f2n;
    double a, b, eps, expected, result;
    sscanf(arg, "%d:%d:%lf:%lf:%lf:%lf", &f1n, &f2n, &a, &b, &eps, &expected);
    result = root(get_func(f1n), get_func(f2n),
                  get_dfunc(f1n), get_dfunc(f2n), a, b, eps);
    printf("%.10f %.10f %.10f\n", result, fabs(result - expected),
           fabs(result - expected) / fabs(expected));
}

static void test_integral(char *arg)
{
    int fn;
    double a, b, eps, expected, result;
    sscanf(arg, "%d:%lf:%lf:%lf:%lf", &fn, &a, &b, &eps, &expected);
    result = integral(get_func(fn), a, b, eps);
    printf("%.10f %.10f %.10f\n", result, fabs(result - expected),
           fabs(result - expected) / fabs(expected));
}

int main(int argc, char *argv[])
{
    static struct option long_opts[] = {
        {"help",        no_argument,       0, 'h'},
        {"root",        no_argument,       0, 'r'},
        {"iterations",  no_argument,       0, 'i'},
        {"test-root",   required_argument, 0, 'R'},
        {"test-integral", required_argument,0, 'I'},
        {0,0,0,0}
    };
    int show_help = 0, show_root = 0, show_iters = 0;
    int opt;
    while ((opt = getopt_long(argc, argv, "hriR:I:", long_opts, NULL)) != -1) {
        switch (opt) {
        case 'h': show_help = 1; break;
        case 'r': show_root = 1; break;
        case 'i': show_iters = 1; break;
        case 'R':
            test_root(optarg);
            return 0;
        case 'I':
            test_integral(optarg);
            return 0;
        default:
            fprintf(stderr, "Try --help\n");
            return 1;
        }
    }
    if (show_help) {
        printf("Options:\n"
               "  -h, --help         print this help\n"
               "  -r, --root         print intersection abscissas\n"
               "  -i, --iterations   print iteration count\n"
               "  -R, --test-root    test root function\n"
               "  -I, --test-integral test integral function\n");
        return 0;
    }
    double eps = 0.0001;
    int iters_root[3];
    double xA = find_root(f1, f2, df1, df2, 1.7, 2.0);
    iters_root[0] = iterators;
    double xB = find_root(f2, f3, df2, df3, 0.0, 0.5);
    iters_root[1] = iterators;
    double xC = find_root(f1, f3, df1, df3, -0.25, 0.0);
    iters_root[2] = iterators;
    if (show_root) {
        printf("A (f1=f2): %.6f\n", xA);
        printf("B (f2=f3): %.6f\n", xB);
        printf("C (f1=f3): %.6f\n", xC);
    }
    if (show_iters) {
        printf("iters: %d %d %d\n", iters_root[0], iters_root[1], iters_root[2]);
    }
    double area = integral(f1, xC, xB, eps) - integral(f3, xC, xB, eps)
                + integral(f1, xB, xA, eps) - integral(f2, xB, xA, eps);
    printf("%.6f\n", area);
    return 0;
}
