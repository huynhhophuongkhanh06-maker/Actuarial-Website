# 1. Start with a Linux machine that already has a C++ compiler installed
FROM gcc:latest

# 2. Create a working directory inside the cloud server
WORKDIR /app

# 3. Copy all your project files from your GitHub into the cloud server
COPY . .

# 4. Compile the C++ code. 
# We use -O3 for maximum Monte Carlo calculation speed and -pthread for multithreading.
RUN g++ -O3 -pthread main.cpp -o actuarial_engine

# 5. Tell the cloud server we will be communicating on port 8080
EXPOSE 8080

# 6. The command to start the engine when the server boots up
CMD ["./actuarial_engine"]