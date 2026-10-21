#include <cassert>
#include <iostream>
#include <optional>
#include <vector>
#include <cstddef>

struct Cursor {
    char* data;
    size_t index = 0;
    size_t line = {1};
};

class GapBuffer : public Cursor {
    public:
        std::vector<std::optional<char>> buffer{8};
        void Insert(size_t index, const char& c){
            moveCursor(index);
            buffer[gap_start] = c;
            cursor.index++;
            gap_start--;
            if (gap_start == gap_end){
                for (int i{}; i < 8;  i++){
                    buffer.insert(buffer.begin() + cursor.index, std::nullopt);
                }
                gap_end += 8;
            }
        };

        auto Size(){
            return buffer.size();
        }
    private:
        Cursor cursor;
        size_t m_line{1};
        size_t gap_start = cursor.index;
        size_t gap_end = gap_start + 8;

        void moveCursor(size_t index){
            cursor.index = index;
            gap_start = cursor.index;
            gap_end = gap_start + (gap_start - gap_end);
        };
};

int main(){
    GapBuffer b;
    std::cout << b.Size();
    return 0;
}

