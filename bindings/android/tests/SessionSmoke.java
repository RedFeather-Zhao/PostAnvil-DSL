import org.postanvil.NativeBridge;

class SessionSmoke {
    public static void main(String[] args) {
        String source = "STATE NUM n = 0\nNEXT n = n + 1\nRULE FILTER \"person\" { n > 0 }";
        String[] labels = {"person"};
        double[] boxes = {0, 0, 1, 1, 0.8};
        NativeBridge.Session camera;
        try (NativeBridge.Program program = new NativeBridge.Program(source)) {
            camera = program.session("test");
        }
        try (NativeBridge.Session session = camera) {
            if (session.step(1, 0, 10, 10, labels, boxes).size() != 0) throw new AssertionError();
            if (session.step(2, 1, 10, 10, labels, boxes).size() != 1) throw new AssertionError();
            session.reset();
            if (session.step(1, 0, 10, 10, labels, boxes).size() != 0) throw new AssertionError();
        }
        System.out.println("Session smoke passed");
    }
}
