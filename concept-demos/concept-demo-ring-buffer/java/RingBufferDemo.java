import java.util.Objects;

public class RingBufferDemo {
    static final class RingBuffer<T> {
        private final Object[] elements;
        private int head; // 下一次读取的位置
        private int tail; // 下一次写入的位置
        private int size; // 消除 head == tail 的满空歧义

        RingBuffer(int capacity) {
            if (capacity <= 0) {
                throw new IllegalArgumentException("capacity must be greater than zero");
            }
            elements = new Object[capacity];
        }

        boolean offer(T value) {
            Objects.requireNonNull(value, "value");
            if (isFull()) {
                return false;
            }

            elements[tail] = value;
            tail = (tail + 1) % elements.length;
            size++;
            return true;
        }

        @SuppressWarnings("unchecked")
        T poll() {
            if (isEmpty()) {
                return null;
            }

            T value = (T) elements[head];
            elements[head] = null; // 不再持有已出队对象，便于 GC 回收
            head = (head + 1) % elements.length;
            size--;
            return value;
        }

        boolean isEmpty() {
            return size == 0;
        }

        boolean isFull() {
            return size == elements.length;
        }

        int size() {
            return size;
        }
    }

    public static void main(String[] args) {
        RingBuffer<Integer> buffer = new RingBuffer<>(3);

        System.out.println("offer 10: " + buffer.offer(10));
        System.out.println("offer 20: " + buffer.offer(20));
        System.out.println("offer 30: " + buffer.offer(30));

        boolean fullOffer = buffer.offer(40);
        System.out.println("offer 40 when full: " + fullOffer);
        check(!fullOffer, "full buffer must reject writes");

        Integer first = buffer.poll();
        System.out.println("poll: " + first);
        check(Integer.valueOf(10).equals(first), "first value must be 10");

        boolean wrappedOffer = buffer.offer(40);
        System.out.println("offer 40 after one poll: " + wrappedOffer);
        check(wrappedOffer, "freed slot must be reusable");

        Integer second = buffer.poll();
        Integer third = buffer.poll();
        Integer fourth = buffer.poll();
        System.out.println("poll sequence: " + second + " " + third + " " + fourth);
        check(Integer.valueOf(20).equals(second)
                && Integer.valueOf(30).equals(third)
                && Integer.valueOf(40).equals(fourth), "FIFO order must survive wrap-around");

        Integer emptyResult = buffer.poll();
        System.out.println("poll when empty: " + (emptyResult == null ? "empty" : "value"));
        check(emptyResult == null, "empty buffer must return null");
        check(buffer.isEmpty() && buffer.size() == 0, "final state must be empty");

        System.out.println("all assertions passed");
    }

    private static void check(boolean condition, String message) {
        if (!condition) {
            throw new AssertionError(message);
        }
    }
}
