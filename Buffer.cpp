#include <cassert>
#include <iostream>
#include <vector>
#include <cstddef>


class GapBuffer {
    public:
        void moveCursorTo(size_t index){
            moveCursor(index - gap_start);
        }

        void insertChar(const char& c){
            if (gap_start == gap_end){
                buffer.resize(16);
                for (int i = 0; i < 16; i++){
                    auto temp = buffer[gap_start + i];
                    buffer[gap_start + i] = buffer[gap_start + i + 16];
                    buffer[gap_start + + 16 + i] = temp; 
                }
                gap_end += 16;
            }

            buffer[gap_start] = c;
            gap_start++;
        };
        
        void insertString(std::string s){
            for (auto i = 0; i < s.length(); i++){
                insertChar(s.at(i));
            }
        }

        const auto Size(){
            return buffer.size() - (gap_end - gap_start);
        }

        const auto Capacity(){
            return buffer.capacity();
        }
    private:
        std::vector<char> buffer = std::vector<char>(16);
        size_t gap_start = 0;
        size_t gap_end = gap_start + 8;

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
        void moveCursor(int distance){
            if (distance > 0){
                for (int i = 0; i < distance; i++){
                    stepCursorForward();
                }
            } else {
                int val = -distance;
                for (int i = 0; i < val; i++){
                    stepCursorBack();
                }
            }
        };
};

int main(){
    GapBuffer b;
    b.insertChar('c');
    for (const auto& item : b.buffer){
        std::cout << item;
    }
    return 0;
}

