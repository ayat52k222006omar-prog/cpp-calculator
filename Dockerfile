
# Use the official GCC image
FROM gcc:14

# Set working directory
WORKDIR /app

# Copy source code
COPY main.cpp .

# Compile C++ application
RUN g++ -std=c++17 -o calculator main.cpp

# Run the application
CMD ["./calculator"]
