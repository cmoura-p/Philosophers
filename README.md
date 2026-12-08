# Philosophers

*42 Porto — Common Core | Rank 03*

## Description

**Philosophers** is a concurrent programming project based on the classic Dining Philosophers Problem, introduced by Edsger Dijkstra.

The project simulates philosophers sitting around a circular table, sharing a limited number of forks while alternating between eating, sleeping, and thinking.

The main challenge is to coordinate concurrent threads and manage shared resources while addressing deadlocks, data races, and starvation.

## Learning Objectives

- Understanding multithreading and concurrent programming.
- Creating and managing POSIX threads.
- Synchronizing access to shared resources using mutexes.
- Understanding deadlocks, race conditions, and starvation.
- Implementing resource allocation strategies.
- Managing time-sensitive operations.
- Managing memory and thread lifecycle.

## Technologies

- C
- POSIX Threads (pthread)
- Mutexes
- Makefile
- Linux / UNIX
- Git

## Simulation Rules

- Each philosopher is represented by an independent thread.
- Philosophers sit around a circular table.
- There is one fork per philosopher.
- A philosopher must acquire two forks before eating.
- After eating, a philosopher releases both forks, sleeps, and then thinks.
- A philosopher dies if the time elapsed since the beginning of their last meal exceeds the allowed survival time.
- The simulation ends when a philosopher dies or when all philosophers have completed the required number of meals, if specified.

## Implementation

### Data Structures

The simulation is organized around two main structures:

| Structure | Responsibility |
|---|---|
| `t_table` | Simulation parameters, shared state, mutexes, forks, and philosopher collection |
| `t_philo` | Individual philosopher ID, thread, meal counter, last meal timestamp, and fork references |

### Thread Management

Each philosopher runs in a dedicated thread created using `pthread_create()`.

The philosopher routine repeatedly executes three activities:

1. Eating.
2. Sleeping.
3. Thinking.

The main thread monitors the simulation and waits for philosopher threads to terminate using `pthread_join()`.

### Fork Management and Deadlock Prevention

Each fork is represented by a mutex, ensuring exclusive access to that resource.

The implementation uses an asymmetric fork acquisition strategy:

- Odd-numbered philosophers acquire their assigned forks in one order.
- Even-numbered philosophers acquire them in the reverse order.

This strategy is designed to prevent circular waiting, one of the necessary conditions for deadlock.

Odd-numbered philosophers also receive a short initial delay to reduce contention when the simulation starts.

### Simulation Monitoring

The monitoring system runs in the main thread and continuously checks:

- Time elapsed since each philosopher's last meal.
- Whether a philosopher has exceeded the allowed survival time.
- The number of meals completed by each philosopher.
- Whether all philosophers have reached the required meal count.

Shared termination flags indicate when the simulation must stop.

### Mutex Synchronization

The implementation uses three categories of mutexes:

| Mutex | Purpose |
|---|---|
| Fork mutexes | Control exclusive access to individual forks |
| Monitor mutex | Coordinate access to shared simulation state and meal information |
| Write mutex | Serialize terminal output |

### Time Management

The simulation uses `gettimeofday()` to calculate timestamps in milliseconds.

A custom `ft_usleep()` function divides waiting periods into short intervals, allowing threads to periodically check whether the simulation has ended.

### Special Cases

The implementation includes specific handling for:

- A single philosopher, who cannot acquire two distinct forks.
- A required meal count of zero.
- Invalid numerical parameters.
- Timing parameters below 60 milliseconds, which generate a warning.

### Resource Management

The project includes dedicated functions for joining threads, destroying mutexes, and releasing dynamically allocated memory.

## Project Structure

| File | Description |
|---|---|
| `philo/main.c` | Program entry point and special cases |
| `philo/parsing.c` | Command-line argument parsing |
| `philo/init.c` | Data, mutex, and thread initialization |
| `philo/dinner.c` | Simulation lifecycle and philosopher thread routine |
| `philo/routine.c` | Fork acquisition, eating, sleeping, and thinking |
| `philo/monitor.c` | Starvation detection and meal completion monitoring |
| `philo/print_utils.c` | Simulation logging and error messages |
| `philo/clear.c` | Resource cleanup |
| `philo/utils.c` | Time management and utility functions |
| `philo/philo.h` | Structures, constants, and function declarations |
| `philo/Makefile` | Compilation and build management |

## Compilation

Clone the repository:

```bash
git clone https://github.com/cmoura-p/Philosophers.git
cd Philosophers/philo
```

Compile the project:

```bash
make
```

The compilation generates the `philo` executable.

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and executable |
| `make re` | Recompile the project |

## Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Parameter | Description |
|---|---|
| `number_of_philosophers` | Number of philosophers and forks |
| `time_to_die` | Maximum time without starting a new meal, in milliseconds |
| `time_to_eat` | Time required to eat, in milliseconds |
| `time_to_sleep` | Time spent sleeping, in milliseconds |
| `number_of_times_each_philosopher_must_eat` | Optional minimum number of meals per philosopher |

### Example

```bash
./philo 5 800 200 200 7
```

This configuration simulates five philosophers, each with a survival time of 800 milliseconds, eating and sleeping periods of 200 milliseconds, and a minimum requirement of seven meals.

### Simulation Output

Each logged event contains a timestamp in milliseconds, the philosopher ID, and the current action.

Example:

```text
0 2 has taken the first fork 🍴
0 2 has taken the second fork 🍴
0 2 is eating 🍝
```

The actual sequence and timestamps depend on thread scheduling.

## Testing

The following scenarios can be used to evaluate the simulation.

| Command | Expected Behavior |
|---|---|
| `./philo 1 800 200 200` | The single philosopher takes one fork and eventually dies |
| `./philo 5 800 200 200` | Continuous simulation without starvation under normal scheduling |
| `./philo 5 800 200 200 7` | Simulation ends after all philosophers complete at least seven meals |
| `./philo 4 410 200 200` | Continuous simulation under suitable scheduling conditions |
| `./philo 4 310 200 100` | A philosopher eventually dies |
| `./philo 5 800 200 200 0` | Simulation exits immediately |

For continuous simulations, press `Ctrl+C` to terminate the program.

### Concurrency Testing

The implementation was tested using Valgrind Helgrind to detect potential data races and synchronization issues.

```bash
valgrind --tool=helgrind ./philo 5 800 200 200 3
valgrind --tool=helgrind ./philo 4 310 200 100
```

Both tests completed with:

```text
ERROR SUMMARY: 0 errors from 0 contexts
```

## Author

[cmoura-p](https://github.com/cmoura-p) — 42 Porto

Developed as part of the 42 Common Core curriculum.