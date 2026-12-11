export module uin.calculs;
export namespace uin {
  double arrondir(double v, int n) {
    double f = 1.0;
    for (int i = 0; i < n; ++i) f *= 10.0;
    double x = v * f;
    long long r = (long long)(x + (x >= 0 ? 0.5 : -0.5));
    return (double)r / f;
  }
}
