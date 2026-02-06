.PHONY: build clean server workers run all

# ============================================================
# BOINC Distributed Computing - Exam Project
# ============================================================
# Usage:
#   make build    - Compile all applications
#   make clean    - Remove all outputs and executables
#   make workers  - Run all workers (3 each)
#   make server   - Start PHP web server
#   make run      - Build + Clean outputs + Run workers
#   make all      - Full demo (build + workers + server info)
# ============================================================

# === BUILD: Compile all applications ===
build:
	@echo "=== Building all applications ==="
	g++ -O3 requirements/pi_montecarlo_req/pi.cpp -o requirements/pi_montecarlo_req/pi_app
	g++ -O3 requirements/euler_req/euler.cpp -o requirements/euler_req/e_app
	g++ -O3 requirements/axb_req/axb.cpp -o requirements/axb_req/axb_app
	g++ -O3 requirements/prime_finder_req/prime.cpp -o requirements/prime_finder_req/prime_app
	@echo "Build complete!"

# === CLEAN: Remove all results and executables ===
clean:
	@echo "=== Cleaning all results ==="
	rm -f requirements/pi_montecarlo_req/out* requirements/pi_montecarlo_req/pi_app
	rm -f requirements/euler_req/out* requirements/euler_req/e_app
	rm -f requirements/axb_req/out* requirements/axb_req/output.txt requirements/axb_req/axb_app
	rm -f requirements/prime_finder_req/out* requirements/prime_finder_req/prime_app
	@echo "Clean complete!"

# === WORKERS: Run all workers sequentially (3 each) ===
workers:
	@echo ""
	@echo "=== Running Pi workers (3) ==="
	cd requirements/pi_montecarlo_req && ./pi_app && cp out out_worker_1
	cd requirements/pi_montecarlo_req && ./pi_app && cp out out_worker_2
	cd requirements/pi_montecarlo_req && ./pi_app && mv out out_worker_3
	@echo ""
	@echo "=== Running Euler workers (3) ==="
	cd requirements/euler_req && ./e_app && cp out_e out_e_worker_1
	cd requirements/euler_req && ./e_app && cp out_e out_e_worker_2
	cd requirements/euler_req && ./e_app && mv out_e out_e_worker_3
	@echo ""
	@echo "=== Running Ax=b workers (3) ==="
	cd requirements/axb_req && ./axb_app && cp output.txt out_axb_worker_1
	cd requirements/axb_req && ./axb_app && cp output.txt out_axb_worker_2
	cd requirements/axb_req && ./axb_app && mv output.txt out_axb_worker_3
	@echo ""
	@echo "=== Running Prime finder workers (3) ==="
	cd requirements/prime_finder_req && ./prime_app && cp out_prime out_prime_worker_1
	cd requirements/prime_finder_req && ./prime_app && cp out_prime out_prime_worker_2
	cd requirements/prime_finder_req && ./prime_app && mv out_prime out_prime_worker_3
	@echo ""
	@echo "=== All workers complete! ==="

# === SERVER: Start PHP development server ===
server:
	@echo "=== Starting PHP server ==="
	@echo "Open: http://localhost:8080/index.php"
	php -S localhost:8080 -t requirements/

# === RUN: Clean results and run workers ===
run: build
	rm -f requirements/*/out*
	$(MAKE) workers

# === ALL: Full demonstration ===
all: run
	@echo ""
	@echo "=== Dashboard available at: http://localhost:8080/index.php ==="
	@echo "Run 'make server' in another terminal to start the web server"

# === Terminal 1 ===
# make server

# === Terminal 2 ===
# make all