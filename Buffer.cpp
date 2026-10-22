#include <cassert>
#include <iostream>
#include <optional>
#include <vector>
#include <cstddef>


class GapBuffer {
    public:
        std::vector<std::optional<char>> buffer;

        void moveCursorTo(int index){
            moveCursor(index - gap_start);
        }

        void insertChar(const char& c){
            if (gap_start == gap_end){
                buffer.reserve(buffer.size() * 2);
            }

            buffer[gap_start] = c;
            gap_start++;
        };
        
        void insertString(std::string s){
            for (int i = 0; i < s.length(); i++){
                insertChar(s.at(i));
            }
        }

        const auto Size(){
            return buffer.size();
        }

        const auto Capacity(){
            return buffer.capacity();
        }
    private:
        size_t gap_start = 0;
        size_t gap_end = gap_start + 8;

        void stepCursorForward(){
            if (gap_start < buffer.capacity() - gap_end){
                auto c = buffer[gap_end + 1];
                buffer[gap_start + 1] = c;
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
    std::cout << b.Size() << '\n';
    std::cout << b.Capacity();
    return 0;
}

