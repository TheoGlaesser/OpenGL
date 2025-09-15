#include <vector>


struct VertexBufferElement {
	unsigned int count;
	unsigned int type;
	bool normalized;
};

class VertexBufferLayout {
private:
	std::vector<VertexBufferElement> Elements;
public:
	template <typename T>
	void push(unsigned int count) {
		static_assert(false);
	}

	template<float>
	void push<float>(unsigned int count) {
		Elements.push_back({count, GL_FLOAT, false)<float>(unsigned int count) {
			Elements.push_back({count, GL_FLOAT, false)
	
};
