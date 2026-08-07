public class BadRingBufferDemo {
    static final class BadRingBuffer {
        private final int[] elements;
        private int head;
        private int tail;

        BadRingBuffer(int capacity) {
            elements = new int[capacity];
        }

        void offer(int value) {
            elements[tail] = value;
            tail = (tail + 1) % elements.length;
        }

        Integer poll() {
            if (isEmpty()) {
                return null;
            }
            int value = elements[head];
            head = (head + 1) % elements.length;
            return value;
        }

        // 错误点：写满一圈时 head 也等于 tail。
        boolean isEmpty() {
            return head == tail;
        }
    }

    public static void main(String[] args) {
        BadRingBuffer buffer = new BadRingBuffer(3);
        buffer.offer(10);
        buffer.offer(20);
        buffer.offer(30);

        System.out.println("after filling: head=" + buffer.head + ", tail=" + buffer.tail);
        System.out.println("empty says: " + buffer.isEmpty());

        Integer result = buffer.poll();
        System.out.println("poll result: "
                + (result == null ? "empty, but 10/20/30 are still in the array" : result));
    }
}
