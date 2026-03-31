#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>

uint32_t readLEB128(std::ifstream &file) {
  uint32_t result = 0;
  uint32_t shift = 0;
  uint8_t byte;
  do {
    file.read(reinterpret_cast<char*>(&byte), 1);
    result |= (byte & 0x7F) << shift;
    shift += 7;
  } while (byte & 0x80);
  return result;
}

std::string readName(std::ifstream &file) {
  uint32_t len = readLEB128(file);
  std::string name(len, '\0');
  file.read(&name[0], len);
  return name;
}

void dumpCustomSection(const std::string &name, const std::vector<uint8_t> &content) {
  std::cout << "[info] Custom Section Detected:" << std::endl;
  std::cout << "[info]   Name: " << name << std::endl;
  std::cout << "[info]   Size: " << content.size() << " bytes" << std::endl;
  
  if (!content.empty()) {
    std::cout << "[info]   Content (hex): ";
    size_t limit = std::min(content.size(), size_t(64));
    for (size_t i = 0; i < limit; ++i) {
      printf("%02x ", content[i]);
    }
    if (content.size() > 64) {
      std::cout << "...";
    }
    std::cout << std::endl;
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <wasm_file>" << std::endl;
    return 1;
  }
  
  std::ifstream file(argv[1], std::ios::binary);
  if (!file) {
    std::cerr << "Error: Cannot open file " << argv[1] << std::endl;
    return 1;
  }
  
  uint32_t magic;
  uint32_t version;
  file.read(reinterpret_cast<char*>(&magic), 4);
  file.read(reinterpret_cast<char*>(&version), 4);
  
  if (magic != 0x6d736100) {
    std::cerr << "Error: Invalid WASM magic number" << std::endl;
    return 1;
  }
  
  std::cout << "Loading WASM file: " << argv[1] << std::endl;
  std::cout << "WASM version: " << version << std::endl << std::endl;
  
  int customSectionCount = 0;
  
  while (file.peek() != EOF) {
    uint8_t sectionId;
    file.read(reinterpret_cast<char*>(&sectionId), 1);
    uint32_t sectionSize = readLEB128(file);
    
    if (sectionId == 0) {
      customSectionCount++;
      std::string name = readName(file);
      uint32_t contentSize = sectionSize - name.size() - 1;
      std::vector<uint8_t> content(contentSize);
      file.read(reinterpret_cast<char*>(content.data()), contentSize);
      
      dumpCustomSection(name, content);
      std::cout << std::endl;
    } else {
      file.seekg(sectionSize, std::ios::cur);
    }
  }
  
  if (customSectionCount == 0) {
    std::cout << "No custom sections found in this WASM file." << std::endl;
  } else {
    std::cout << "Total custom sections found: " << customSectionCount << std::endl;
  }
  
  return 0;
}
