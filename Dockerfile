# 1. Start with a Linux machine that already has a C++ compiler installed
FROM gcc:latest

# 2. NEW: Install the ASIO networking library that Crow needs to run
RUN apt-get update && apt-get install -y libasio-dev

# 3. Create a working directory inside the cloud server
WORKDIR /app

# 4. Copy all your project files from your GitHub into the cloud server
COPY . .

# 5. Compile the C++ code
RUN g++ -O3 -pthread main.cpp -o actuarial_engine

# 6. Tell the cloud server we will be communicating on port 8080
EXPOSE 8080

# 7. The command to start the engine when the server boots up
CMD ["./actuarial_engine"]