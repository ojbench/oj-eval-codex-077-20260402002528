// sjtu::CrossArray implementation header
// No STL usage per problem requirement.

namespace sjtu {

class CrossArray {
private:
    int max_lines;
    int **lines;
    int *line_lengths;
    int next_insert_index;

    void copy_from(const CrossArray &o) {
        max_lines = o.max_lines;
        next_insert_index = o.next_insert_index;
        lines = max_lines ? new int*[max_lines] : nullptr;
        line_lengths = max_lines ? new int[max_lines] : nullptr;
        for (int i = 0; i < max_lines; ++i) {
            line_lengths[i] = o.line_lengths[i];
            if (o.lines[i] && o.line_lengths[i] > 0) {
                lines[i] = new int[o.line_lengths[i]];
                for (int j = 0; j < o.line_lengths[i]; ++j) lines[i][j] = o.lines[i][j];
            } else {
                lines[i] = nullptr;
            }
        }
    }

public:
    explicit CrossArray(int lines_count) {
        if (lines_count < 0) lines_count = 0;
        max_lines = lines_count;
        lines = max_lines ? new int*[max_lines] : nullptr;
        line_lengths = max_lines ? new int[max_lines] : nullptr;
        for (int i = 0; i < max_lines; ++i) {
            lines[i] = nullptr;
            line_lengths[i] = 0;
        }
        next_insert_index = 0;
    }

    CrossArray(const CrossArray & o) {
        lines = nullptr;
        line_lengths = nullptr;
        max_lines = 0;
        next_insert_index = 0;
        copy_from(o);
    }

    // Optional: assignment operator for safety (not required)
    CrossArray & operator=(const CrossArray &o) {
        if (this == &o) return *this;
        if (lines) {
            for (int i = 0; i < max_lines; ++i) {
                if (lines[i]) delete [] lines[i];
            }
            delete [] lines;
            lines = nullptr;
        }
        if (line_lengths) {
            delete [] line_lengths;
            line_lengths = nullptr;
        }
        copy_from(o);
        return *this;
    }

    CrossArray & WhichGreater(CrossArray & o) {
        long long cnt_this = 0, cnt_o = 0;
        for (int i = 0; i < max_lines; ++i) cnt_this += (long long)line_lengths[i];
        for (int i = 0; i < o.max_lines; ++i) cnt_o += (long long)o.line_lengths[i];
        if (cnt_this >= cnt_o) return *this;
        return o;
    }

    bool IsSame(const CrossArray & o) {
        return lines == o.lines;
    }

    bool InsertArrays(const int * Input, int size) {
        if (next_insert_index >= max_lines) return false;
        if (size > 0) {
            int *arr = new int[size];
            for (int i = 0; i < size; ++i) arr[i] = Input[i];
            lines[next_insert_index] = arr;
            line_lengths[next_insert_index] = size;
        } else {
            lines[next_insert_index] = nullptr;
            line_lengths[next_insert_index] = 0;
        }
        ++next_insert_index;
        return true;
    }

    void AppendArrays(const int * Input,int Line,int size) {
        if (size <= 0) return;
        int old_len = line_lengths[Line];
        int new_len = old_len + size;
        int *new_arr = new int[new_len];
        if (old_len > 0 && lines[Line]) {
            for (int i = 0; i < old_len; ++i) new_arr[i] = lines[Line][i];
        }
        for (int i = 0; i < size; ++i) new_arr[old_len + i] = Input[i];
        if (lines[Line]) delete [] lines[Line];
        lines[Line] = new_arr;
        line_lengths[Line] = new_len;
    }

    void DoubleCrossLength() {
        int new_max = (max_lines > 0) ? (max_lines << 1) : 1;
        int **new_lines = new int*[new_max];
        int *new_lengths = new int[new_max];
        int i = 0;
        for (; i < max_lines; ++i) {
            new_lines[i] = lines ? lines[i] : nullptr;
            new_lengths[i] = line_lengths ? line_lengths[i] : 0;
        }
        for (; i < new_max; ++i) {
            new_lines[i] = nullptr;
            new_lengths[i] = 0;
        }
        if (lines) delete [] lines;
        if (line_lengths) delete [] line_lengths;
        lines = new_lines;
        line_lengths = new_lengths;
        max_lines = new_max;
    }

    const int * AtArray(int i) {
        return lines[i];
    }

    int & At(int i , int j) {
        return lines[i][j];
    }

    ~CrossArray() {
        if (lines) {
            for (int i = 0; i < max_lines; ++i) {
                if (lines[i]) delete [] lines[i];
            }
            delete [] lines;
            lines = nullptr;
        }
        if (line_lengths) {
            delete [] line_lengths;
            line_lengths = nullptr;
        }
        max_lines = 0;
        next_insert_index = 0;
    }
};

} // namespace sjtu

