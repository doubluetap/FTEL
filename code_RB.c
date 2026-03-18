//1. Struct của RBC (Ring Buffer Char)

typedef struct 
{
    uint16_t tall_index;
    uint16_t head_index;
    uint16_t fill_size;
    uint16_t buffer_size;
    uint8_t* buffer;
} ring_buffer_char_t;

//2. Hàm khởi tạo RBC

void ring_buffer_char_init(ring_buffer_char_t* ring_buffer, void* buffer, uint16_t buffer_size){
    ring_buffer->tall_index=0;
    ring_buffer->head_index=0;
    ring_buffer->fill_size=0;
    ring_buffer->buffer_size=buffer_size;
    ring_buffer->buffer=buffer;
}

//3. Để thêm một kí tự, sử dụng hàm put(thêm) với code:

void ring_buffer_char_put (ring_buffer_char_t* ring_buffer, uint8_t c){
    uint16_t next_tail_index;
    uint16_t next_head_index;
    ring_buffer->buffer[ring_buffer->tail_index] = c;
    next_tail_index = (++ring_buffer->tail_index) % ring_buffer->buffer_size;
    ring_buffer->tail_index = next_tail_index;
    if(ring_buffer->fill_size == ring_buffer->buffer_size){
        next_head_index = (++ring_buffer->head_index) % ring_buffer->buffer.size;
        ring_buffer->head_index = next_head_index;
    }
    else{
        ring_buffer->fill_size++;
    }
}

//4. Để lấy một kí tự, sử dụng hàm get với code:


uint8_t ring_buffer_char_get(ring_buffer_char_t* ring_buffer){
    uint16_t ret = 0;
    uint16_t next_head_index;
    if(ring_buffer->fill_size){
        ret = ring_buffer->buffer[ring_buffer->head_index];
        next_head_index = (++ring_buffer->head_index) % ring_buffer->buffer_size;
        ring_buffer ->fill_size--;
    }
    return ret;
}

// 5. Các chức năng khác để kiểm tra buffer đang empty hoặc đầy

bool ring_buffer_char_is_empty (ring_buffer_char_t* ring_buffer){
    return (ring_buffer->fill_size==0) ? true :false;
}

bool ring_buffer_char_is_full (ring_buffer_char_t* ring_buffer){
    return (ring_buffer->fill_size == ring_buffer->buffer_size) ? true :false;
}