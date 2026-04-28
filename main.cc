#include "Entry.h"
#include "Directory.h"
#include "File.h"

#include <sstream>
#include <string>

static void split_path(const std::string& full, std::string& dirPath, std::string& name)
{
    size_t pos = full.rfind('/');
    if (pos == std::string::npos) {
        dirPath = full;
        name.clear();
    } else {
        dirPath = full.substr(0, pos);
        name = full.substr(pos + 1);
    }
}

//This function finds directory with the given name(2nd argument) from the given path(1st argument)
//For example below finds "world" directory from the root directory
//find_directory(&root, "world");
Entry* find_directory(Directory* root, const std::string& path)
{
    //Implement your code here.
    //Leverage find member function.
    //...
    if (!root) return 0;

    if (path == "root" || path.empty()) {
        return root;
    }

    std::string remaining = path;

    if (remaining.compare(0, 4, "root") == 0) {
        if (remaining.size() == 4) {
            return root;
        } else if (remaining.size() > 4 && remaining[4] == '/') {
            remaining = remaining.substr(5);
        } else {
            return 0;
        }
    }

    Directory* current = root;
    std::string token;
    std::istringstream iss(remaining);
    while (std::getline(iss, token, '/')) {
        if (token.empty()) continue;
        Entry* child = current->find(token);
        if (!child) return 0;
        Directory* subdir = dynamic_cast<Directory*>(child);
        if (!subdir) return 0;
        current = subdir;
    }
    return current;
}

void exec_cmd(Directory* root,std::string cmd)
{
  //*****Do NOT MODIFY START*****
  std::istringstream iss1(cmd),iss2(cmd);
  std::string token;
  std::getline(iss2,token,' ');
  std::getline(iss1,token,' ');
  //*****DO NOT MODIFY END*****

  //Implement your code here
  //...
  std::string command = token;

  if (command == "mkdir") {
      std::string path;
      iss1 >> path;

      if (path.empty()) return;

      std::string dirPath, dirName;
      split_path(path, dirPath, dirName);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          std::cout << "no such directory" << std::endl;
          return;
      }

      if (parentDir->find(dirName)) {
          std::cout << "directory already exists" << std::endl;
          return;
      }

      parentDir->add(new Directory(dirName));
  }
  else if (command == "touch") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      std::string dirPath, fileName;
      split_path(path, dirPath, fileName);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          std::cout << "no such directory" << std::endl;
          return;
      }

      Entry* existed = parentDir->find(fileName);
      if (existed) {
          std::cout << "file already exists" << std::endl;
          return;
      }

      parentDir->add(new File(fileName));
  }
  else if (command == "echo") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      std::string dirPath, fileName;
      split_path(path, dirPath, fileName);

      std::string content;
      std::getline(iss1, content);
      if (!content.empty() && content[0] == ' ')
          content.erase(0, 1);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          return;
      }

      Entry* existed = parentDir->find(fileName);
      File* f = dynamic_cast<File*>(existed);
      if (!f) {
          parentDir->add(new File(fileName, content));
      } else {
          std::string msg = f->content(content);
          std::cout << msg << std::endl;
          std::cout << std::endl;
      }
  }
  else if (command == "ls") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      Entry* dirEntry = find_directory(root, path);
      Directory* dir = dynamic_cast<Directory*>(dirEntry);
      if (!dir) {
          std::cout << "no such directory" << std::endl;
          return;
      }
      std::string out = dir->content();
      if (!out.empty()) {
          std::cout << out << std::endl;
      } else {
          std::cout << std::endl;
      }
      std::cout << std::endl;
  }
  else if (command == "tree") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      Entry* dirEntry = find_directory(root, path);
      Directory* dir = dynamic_cast<Directory*>(dirEntry);
      if (!dir) {
          std::cout << "no such directory" << std::endl;
          return;
      }
      std::cout << *dir << std::endl;
  }
  else if (command == "cat") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      std::string dirPath, fileName;
      split_path(path, dirPath, fileName);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          std::cout << "no such file" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* e = parentDir->find(fileName);
      File* f = dynamic_cast<File*>(e);
      if (!f) {
          std::cout << "no such file" << std::endl;
          std::cout << std::endl;
          return;
      }

      std::string text = f->content();
      std::cout << text << std::endl;
      std::cout << std::endl;
  }
  else if (command == "mv") {
      std::string srcPath, dstPath;
      iss1 >> srcPath >> dstPath;
      if (srcPath.empty() || dstPath.empty()) return;

      std::string srcDirPath, srcName;
      split_path(srcPath, srcDirPath, srcName);

      Entry* srcParentEntry = find_directory(root, srcDirPath);
      Directory* srcParent = dynamic_cast<Directory*>(srcParentEntry);
      if (!srcParent) {
          std::cout << "no such file or directory" << std::endl;
          return;
      }

      Entry* targetBeforeCheck = srcParent->find(srcName);
      if (!targetBeforeCheck) {
          std::cout << "no such file or directory" << std::endl;
          return;
      }

      Entry* moved = srcParent->remove(srcName);

      Entry* dstDirEntry = find_directory(root, dstPath);
      Directory* dstDir = dynamic_cast<Directory*>(dstDirEntry);
      if (!dstDir) {
          std::cout << "no such file or directory" << std::endl;
          if (moved) srcParent->add(moved);
          return;
      }

      if (!dstDir->add(moved)) {
          srcParent->add(moved);
      }
  }
  else if (command == "cp") {
      std::string srcPath, dstPath;
      iss1 >> srcPath >> dstPath;
      if (srcPath.empty() || dstPath.empty()) return;

      std::string srcDirPath, srcName;
      split_path(srcPath, srcDirPath, srcName);

      Entry* srcParentEntry = find_directory(root, srcDirPath);
      Directory* srcParent = dynamic_cast<Directory*>(srcParentEntry);
      if (!srcParent) {
          std::cout << "no such file or directory" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* srcEntry = srcParent->find(srcName);
      if (!srcEntry) {
          std::cout << "no such file or directory" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* dstDirEntry = find_directory(root, dstPath);
      Directory* dstDir = dynamic_cast<Directory*>(dstDirEntry);
      if (!dstDir) {
          std::cout << "no such file or directory" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* copy = srcEntry->clone();
      if (!dstDir->add(copy)) {
          delete copy;
      }
  }
  else if (command == "rmdir") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      std::string dirPath, dirName;
      split_path(path, dirPath, dirName);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          std::cout << "no such directory" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* e = parentDir->find(dirName);
      Directory* dir = dynamic_cast<Directory*>(e);
      if (!dir) {
          std::cout << "no such directory" << std::endl;
          std::cout << std::endl;
          return;
      }

      Entry* removed = parentDir->remove(dirName);
      delete removed;
  }
  else if (command == "rm") {
      std::string path;
      iss1 >> path;
      if (path.empty()) return;

      std::string dirPath, fileName;
      split_path(path, dirPath, fileName);

      Entry* parentEntry = find_directory(root, dirPath);
      Directory* parentDir = dynamic_cast<Directory*>(parentEntry);
      if (!parentDir) {
          std::cout << "no such file" << std::endl;
          return;
      }

      Entry* e = parentDir->find(fileName);
      File* f = dynamic_cast<File*>(e);
      if (!f) {
          std::cout << "no such file" << std::endl;
          return;
      }

      Entry* removed = parentDir->remove(fileName);
      delete removed;
  }
}


int main()
{
  //*****Do NOT MODIFY START*****
    Directory root("root");
    root.add(new Directory("hello"));
    std::cout << root << std::endl; //this prints all the directories and files in root directory. (the result of tree command)

    std::string inputBuffer;
    while(1){
      std::getline(std::cin,inputBuffer);
      if(inputBuffer.compare("exit")==0) break;
      exec_cmd(&root,inputBuffer);
    }
  //*****DO NOT MODIFY END*****

}
