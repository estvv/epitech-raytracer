##
## EPITECH PROJECT, 2024
## Raytracer
## File description:
## script.py
##

"""
This script is used to transforme a .obj into a .cfg

"""
def read_obj_file(file_path):
    obj_data = {
        "vertices": [],
        "normals": [],
        "faces": [],
    }

    try:
        with open(file_path, 'r') as file:
            for line in file:
                if line.startswith('v '):  # Vertex definition
                    parts = line.strip().split()
                    vertex = tuple(map(float, parts[1:]))
                    obj_data["vertices"].append(vertex)
                elif line.startswith('vn '): # Normal definition
                    parts = line.strip().split()
                    normal = tuple(map(float, parts[1:]))
                    obj_data["normals"].append(normal)
                elif line.startswith('f '):  # Face definition
                    parts = line.strip().split()
                    face = []
                    normals = []
                    for part in parts[1:]:
                        indices = part.split('/')
                        face.append(int(indices[0]))
                        if len(indices) > 2 and indices[2]:
                            normals.append(int(indices[2]))
                    obj_data["faces"].append((tuple(face), tuple(normals) if normals else None))
    except FileNotFoundError:
        print(f"Error: File '{file_path}' not found.")
    except Exception as e:
        print(f"An error occurred: {e}")

    return obj_data

def write_cfg_file(obj_data, output_file_path, triangle_path, color_path, material_path, position_offset):
    try:
        centroid = [0, 0, 0]
        if obj_data["vertices"]:
            centroid[0] = sum(vertex[0] for vertex in obj_data["vertices"]) / len(obj_data["vertices"])
            centroid[1] = sum(vertex[1] for vertex in obj_data["vertices"]) / len(obj_data["vertices"])
            centroid[2] = sum(vertex[2] for vertex in obj_data["vertices"]) / len(obj_data["vertices"])
        with open(output_file_path, 'w') as file:
            for face in obj_data["faces"]:
                if len(face[0]) == 3:  # Ensure the face is a triangle
                    triangle = [obj_data["vertices"][index - 1] for index in face[0]]
                    normal = obj_data["normals"][face[1][0] - 1] if face[1] else (0, 0, 0)
                    file.write("{\n")
                    file.write(f"\t@include \"{triangle_path}\"\n")
                    file.write(f"\t@include \"{color_path}\"\n")
                    file.write(f"\tmaterial = \"{material_path}\"\n")
                    file.write(f"\tpositionA: {{x = {triangle[0][0]}, y = {triangle[0][1]}, z = {triangle[0][2]}}}\n")
                    file.write(f"\tpositionB: {{x = {triangle[1][0]}, y = {triangle[1][1]}, z = {triangle[1][2]}}}\n")
                    file.write(f"\tpositionC: {{x = {triangle[2][0]}, y = {triangle[2][1]}, z = {triangle[2][2]}}}\n")
                    file.write(f"\tnormal: {{x = {normal[0]}, y = {normal[1]}, z = {normal[2]}}}\n")
                    file.write(f"\tcentroid: {{x = {centroid[0]}, y = {centroid[1]}, z = {centroid[2]}}}\n")
                    file.write(f"\tposition: {{x = {position_offset[0]}, y = {position_offset[1]}, z = {position_offset[2]}}}\n")
                    file.write("},\n")
                else:
                    print(f"Skipping non-triangular face: {face}")
    except Exception as e:
        print(f"An error occurred while writing the .cfg file: {e}")

def main():
    obj_file_path = input("Enter the path to the .obj file: ")
    output_cfg_path = input("Enter the path to the output .cfg file: ")
    triangle_path = input("Enter the path to the triangle configuration file (default: 'triangle.cfg'): ") or "utils/primitives/triangle.cfg"
    color_path = input("Enter the path to the color configuration file (default: 'red.cfg'): ") or "utils/color/red.cfg"
    material_path = input("Enter the material name (default: 'flat'): ") or "flat"
    position_x = float(input("Enter the offset in x (default 0): ") or 0)
    position_y = float(input("Enter the offset in y (default 0): ") or 0)
    position_z = float(input("Enter the offset in z (default 0): ") or 0)
    position_offset = [position_x, position_y, position_z]

    obj_data = read_obj_file(obj_file_path)
    write_cfg_file(obj_data, output_cfg_path, triangle_path, color_path, material_path, position_offset)

if __name__ == "__main__":
    main()