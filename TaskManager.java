import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public class TaskManager {

    enum Status { TODO, DONE }

    static class Task {
        private final int id;
        private final String title;
        private Status status;

        Task(int id, String title) {
            this.id = id;
            this.title = title;
            this.status = Status.TODO;
        }

        void complete() {
            status = Status.DONE;
        }

        @Override
        public String toString() {
            return id + " | " + status + " | " + title;
        }
    }

    private final List<Task> tasks = new ArrayList<>();
    private int nextId = 1;

    public void addTask(String title) {
        if (title == null || title.isBlank()) {
            throw new IllegalArgumentException("Title cannot be empty.");
        }
        tasks.add(new Task(nextId++, title));
    }

    public void completeTask(int id) {
        for (Task task : tasks) {
            if (task.id == id) {
                task.complete();
                return;
            }
        }
        throw new IllegalArgumentException("Task not found.");
    }

    public void printTasks() {
        tasks.forEach(System.out::println);
    }

    public static void main(String[] args) {
        TaskManager manager = new TaskManager();
        manager.addTask("Review Java collections");
        manager.addTask("Write unit tests");
        manager.completeTask(1);

        System.out.println("Current tasks:");
        manager.printTasks();

        // Simple interactive input example:
        try (Scanner scanner = new Scanner(System.in)) {
            System.out.print("\nAdd another task (or press Enter to skip): ");
            String title = scanner.nextLine();
            if (!title.isBlank()) {
                manager.addTask(title);
                manager.printTasks();
            }
        }
    }
}
