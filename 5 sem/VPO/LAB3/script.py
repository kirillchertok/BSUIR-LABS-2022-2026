import os

def create_nested_folders(base_path, depth):
    current_path = base_path
    for i in range(depth):
        current_path = os.path.join(current_path, f"folder_{i+1}")
        os.makedirs(current_path, exist_ok=True)

base_directory = "../LAB3/test2"
create_nested_folders(base_directory, 200)