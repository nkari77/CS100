#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

class Triangle{
	private:
		int base;
		int height;
	public:
		void set_base(int w);
        void set_height(int h);
		double triArea();
};

#endif /* TRIANGLE_HPP */
