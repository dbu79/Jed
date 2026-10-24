#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include <cstddef>


class GapBuffer {
    public:
        GapBuffer(size_t capacity = 8) : buffer(capacity = 0 ? 1 : capacity), gap_start(0), gap_end(buffer.size()) {}

        void moveCursorTo(size_t pos){
            if (pos < gap_start){
                size_t distance = pos - gap_start;
                std::copy_backward(buffer.begin() + pos, buffer.begin() + gap_start, buffer.begin());
                gap_start -= distance;
                gap_end -= distance;
            } else if (pos > gap_start){
                size_t distance = gap_start - pos;
                std::copy_backward(buffer.begin() + gap_end, buffer.begin() + gap_end + distance, buffer.begin() + gap_start);
                gap_start += distance;
                gap_end += distance;
            }
        }

        void insertChar(const char& c){
            if (gap_start == gap_end){
                buffer.resize(buffer.size() + 8);
                gap_start++;
                gap_end += 8;
            }

            buffer[gap_start] = c;
            gap_start++;
        };
        
        void insertString(std::string s){
            for (std::string::size_type i = 0; i < s.length(); i++){
                insertChar(s.at(i));
            }
        }
        
        void printItems(){
            for (size_t i = 0; i < buffer.size(); i++){
                std::cout << ">" << buffer[i];
            }
            std::cout << "\n";
        }

        size_t Size() const {
            // Size of text
            return buffer.size() - (gap_end - gap_start);
        }

        size_t Capacity() const {
            // Total slots in array (text and gap)
            return buffer.size();
        }

        size_t Cursor() const {
            return gap_start;
        }
    private:
        std::vector<char> buffer;
        size_t gap_start;
        size_t gap_end;

        void stepCursorForward(){
            if (gap_end < buffer.size()){
                auto c = buffer[gap_end + 1];
                buffer[gap_start] = c;
                gap_start++;
                gap_end++;
            }
        }

        void stepCursorBack(){
            if (gap_start > 0){
                auto c = buffer[gap_start - 1];
                buffer[gap_end - 1] = c;
                gap_start--;
                gap_end--;
            }
        }
};

int main(){
    GapBuffer b;
    b.insertString("abcdefghi");
    b.printItems();
    std::cout << b.Size() << "\n";
    std::cout << b.Capacity();
    return 0;
}

