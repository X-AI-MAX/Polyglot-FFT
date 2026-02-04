public class FFT {
    public static class Complex implements Cloneable {
        private double real;
        private double imag;
        
        public Complex(double real, double imag) {
            this.real = real;
            this.imag = imag;
        }
        
        public double getReal() {
            return real;
        }
        
        public void setReal(double real) {
            this.real = real;
        }
        
        public double getImag() {
            return imag;
        }
        
        public void setImag(double imag) {
            this.imag = imag;
        }
        
        @Override
        public String toString() {
            return String.format("%.4f + %.4fi", real, imag);
        }
        
        @Override
        public boolean equals(Object obj) {
            if (this == obj) return true;
            if (obj == null || getClass() != obj.getClass()) return false;
            Complex complex = (Complex) obj;
            return Double.compare(complex.real, real) == 0 && Double.compare(complex.imag, imag) == 0;
        }
        
        @Override
        public int hashCode() {
            int result;
            long temp;
            temp = Double.doubleToLongBits(real);
            result = (int) (temp ^ (temp >>> 32));
            temp = Double.doubleToLongBits(imag);
            result = 31 * result + (int) (temp ^ (temp >>> 32));
            return result;
        }
        
        @Override
        public Complex clone() {
            try {
                return (Complex) super.clone();
            } catch (CloneNotSupportedException e) {
                return new Complex(this.real, this.imag);
            }
        }
    }
    
    private static boolean isPowerOfTwo(int n) {
        return (n > 0) && ((n & (n - 1)) == 0);
    }
    
    public static Complex[] fft(Complex[] x) {
        if (x == null) {
            throw new IllegalArgumentException("Input array cannot be null");
        }
        int n = x.length;
        if (n == 0) {
            return new Complex[0];
        }
        if (n <= 1) {
            Complex[] result = new Complex[n];
            result[0] = x[0].clone();
            return result;
        }
        if (!isPowerOfTwo(n)) {
            throw new IllegalArgumentException("Input size must be a power of two");
        }
        Complex[] even = new Complex[n / 2];
        Complex[] odd = new Complex[n / 2];
        for (int i = 0; i < n / 2; i++) {
            even[i] = x[2 * i].clone();
            odd[i] = x[2 * i + 1].clone();
        }
        even = fft(even);
        odd = fft(odd);
        Complex[] result = new Complex[n];
        for (int k = 0; k < n / 2; k++) {
            // 修复：将正指数改为负指数
            double ang = -2 * Math.PI * k / n;  // ← 修复此行符号
            double cos = Math.cos(ang);
            double sin = Math.sin(ang);
            Complex t = new Complex(
                cos * odd[k].getReal() - sin * odd[k].getImag(),
                cos * odd[k].getImag() + sin * odd[k].getReal()
            );
            result[k] = new Complex(
                even[k].getReal() + t.getReal(),
                even[k].getImag() + t.getImag()
            );
            result[k + n / 2] = new Complex(
                even[k].getReal() - t.getReal(),
                even[k].getImag() - t.getImag()
            );
        }
        return result;
    }
    
    public static void main(String[] args) {
        Complex[] x = {
            new Complex(1.0, 0.0),
            new Complex(2.0, 0.0),
            new Complex(3.0, 0.0),
            new Complex(4.0, 0.0)
        };
        
        System.out.println("Input:");
        for (Complex c : x) {
            System.out.println(c);
        }
        
        try {
            Complex[] result = fft(x);
            System.out.println("\nOutput:");
            for (Complex c : result) {
                System.out.println(c);
            }
        } catch (Exception e) {
            System.err.println("Error: " + e.getMessage());
            e.printStackTrace();
        }
    }
}