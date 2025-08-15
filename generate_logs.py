import random
import sys

log_levels = ["INFO", "DEBUG", "WARNING", "ERROR", "CRITICAL"]
messages = [
    "System startup sequence initiated.",
    "Loading configuration from /etc/config.xml.",
    "Cache size set to 1024MB.",
    "Deprecated API version used. Please upgrade.",
    "Network service started on port 8080.",
    "Failed to connect to database: Connection refused.",
    "User 'admin' logged in from 192.168.1.100.",
    "Data processing task #1 started.",
    "Null pointer exception in module 'DataProcessor' at line 256.",
    "Disk space is running low (95% usage).",
    "Data processing task #1 finished.",
    "System shutting down."
]

num_lines = 10_000_000
file_name = "large_sample.log"

print(f"Generating {file_name} with {num_lines} lines...")

try:
    with open(file_name, "w") as f:
        for i in range(num_lines):
            # Print progress every 1 million lines
            if (i + 1) % 1_000_000 == 0:
                print(f"... wrote {i + 1} lines")

            level = random.choice(log_levels)
            message = random.choice(messages)
            f.write(f"{level}: {message} Line {i+1}\\n")
        
        # Explicitly flush the buffer to disk
        print("Flushing data to disk...")
        f.flush()

except Exception as e:
    print(f"An error occurred: {e}")
    sys.exit(1)

print(f"Successfully generated {file_name}.")
