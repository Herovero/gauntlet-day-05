# When NOT to use a pattern

## Singleton, refuse when: managing core services with mutable state (e.g., a Global `GameSettings` or `DatabaseConnection` manager)
Instead: Use Dependency Injection. Instantiate the service at the application root (e.g., `main()`) and pass it as a reference or shared pointer (e.g., `DatabaseConnection& db`) into the constructors of classes that need it.
Testability cost: A Singleton creates hidden dependencies and shared global state across unit tests. For example, if a `GameSettings` Singleton is used, Test A might change the game difficulty to "Hard" to test enemy scaling. If Test B runs immediately after and expects the default "Normal" difficulty, Test B will fail. Because the state leaks between tests, the test suite becomes dependent on execution order, making it fragile and preventing parallel test execution. You also cannot easily mock a tightly-coupled Singleton to simulate edge cases (like a simulated database timeout) without complex teardown logic.

## Visitor, refuse when: the object hierarchy (the "Elements") is highly volatile and frequently gets new classes added (e.g., rapidly prototyping dozens of new `Enemy` types in an RPG).
Instead: Use standard polymorphism (adding virtual methods directly to the base class, e.g., `virtual void applyEffect() = 0`) or adopt an Entity-Component-System (ECS) architecture where behaviors and data are composed flexibly rather than mapped out in rigid interfaces.
Testability cost: The Visitor pattern tightly couples operations to the entire class hierarchy. If you add a new `Rat` entity to the game, you must update the `Visitor` base class interface (`virtual void visit(Rat&) = 0`). This immediately breaks compilation for all existing concrete visitors (like `DescribeVisitor` or `TotalHpVisitor`) and their associated unit tests until they are all updated. It creates a fragile testing environment where introducing a new element forces rewrites of mock visitors and breaks unrelated operation tests.

# When NOT to use a pattern

## Singleton, refuse when: managing shared state or core services (e.g., Audio Manager, Settings, or Database).
Instead: Pass dependencies directly into constructors where needed (Dependency Injection).
Testability cost: Singletons create global state that leaks between unit tests. If Test A changes a setting, Test B might fail unexpectedly because it inherited that change. This makes tests order-dependent, fragile, and impossible to run in parallel.

## Visitor, refuse when: the class hierarchy changes often (e.g., regularly adding new enemy types to a game).
Instead: Use standard virtual methods on the base class or an Entity-Component-System (ECS) architecture.
Testability cost: Every time a new class is added, the `Visitor` interface must change. This immediately breaks all existing visitors and their unit tests, forcing you to update and re-test unrelated code every time the hierarchy expands.