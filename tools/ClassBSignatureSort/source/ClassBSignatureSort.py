#-----------------------------------------------------------------------------------------------------------------------------------------------------
#
# Description:
#    Script alphabetically aligns the files in the auto generated ClassB_Siganture.h file.
#
# Installation Details:
#    Intended to be added to the build.bat and/or the build_debug.bat files.
#
#    The script only modifies the code that is defined in comments, so no changes are made to the .s19 file.
#
#    The ClassBSignatureSort.exe should be loaded in the "tools\ClassBSignatureSort\ClassBSignatureSort.exe".
#
#    The following is an example of where the call the ClassBSignatureSort.exe can be inserted into the build.bat
#
#        cd tools
#        
#        cd Utilities
#        
#        Regenerate.exe 
#        
#        cd..
#        cd..
#        if exist tools\ClassBSignatureSort\ClassBSignatureSort.exe (
#            @echo Run ClassBSignatureSort
#            tools\ClassBSignatureSort\ClassBSignatureSort.exe
#            goto ClassBSignatureSortRan
#        )
#        @echo ClassBSignatureSort not found
#        :ClassBSignatureSortRan
#        
#        cd tools
#        cd Utilities
#        
#        PathBuilder.exe
#        
#        
#        cd ..
#        
#
# Revision History
#    major.minor.patch
#        major    incremented when incompatible API changes are made
#        minor    incremented when functionality is added in a backwards-compatible manner
#        patch    incremented when backwards compatible bug fixes are made
#
# 1.0.0    Initial release.
from tkinter.constants import CURRENT

#Define the module version
MODULE_VERSION_MAJOR = "1"
MODULE_VERSION_MINOR = "0"
MODULE_VERSION_PATCH = "0"


import os
import sys 
import operator




#--------------------------------------------------------------
#    @brief    Searches the path for the requested file.
#
#    @param    name    the name of the file to find
#    @param    path    the directory to search
#
#    @return   "NULL"         the name could not be found in the path
#    @return   "directory"    the full file path of the requested name
#--------------------------------------------------------------
def FindFile(name, path):
    for root, dirs, files in os.walk(path):
        if name in files:
            return os.path.join(root, name)
    return "NULL"


def OrderFilesAlphabetically(fileToEdit):
    # Save the file to a list
    with open(fileToEdit, 'r') as file_pointer:
        orginalFile = file_pointer.readlines()
        
    modifiedFile = orginalFile  #make a copy of the original file to make the modifications in 
        
    # The list of files and their signatures will start at
    #     // Class B Files found in this project:
    #     and end at a blank line
    headerFound = False
    for lineNumber in range(0, len(modifiedFile)):
        if modifiedFile[lineNumber].find("Class B Files found in this project:") > -1:
            # header // Class B Files found in this project: has been found
            headerFound = True
            headerLineNumber = lineNumber

            #create a list of all the files
            lineNumber += 1
            files = []
            while 1 == 1:
                if modifiedFile[lineNumber] != "\n":
                    files.append(modifiedFile[lineNumber])
                    lineNumber += 1
                else:
                    break # exit while loop
                
            # check that there is 2 or more files to sort, no reason to sort 1 file
            if len(files) >= 2:                    
                # copy the file name and signature in a list for sorting
                class class_fileList:
                    def __init__(self, name, line):
                        self.name = name
                        self.line = line
                fileList = []    
                for index in range(0, len(files)):
                    fileInfo = []
                    fileInfo = files[index].split(" ")
                    fileList.append(class_fileList(fileInfo[4], files[index]))
                    
                # sort the list of files by name
                fileList.sort(key=operator.attrgetter('name'))       
                
                #starting at the header, remove all the original file names and signatures.
                while 1 == 1:
                    if modifiedFile[headerLineNumber + 1] != "\n":
                        modifiedFile.pop(headerLineNumber + 1)
                    else:
                        break
                    
                #insert the sorted signatures
                for index in range(0, len(fileList)):
                    modifiedFile.insert(headerLineNumber + 1 + index, fileList[index].line)
                    
                # insert the comment that the tool has sorted the list of files
                TOOL_SORTED_LIST_COMMENT = "List of files alphabetically sorted by tool ClassBSignatureSort.exe"
                if modifiedFile[headerLineNumber - 1].find(TOOL_SORTED_LIST_COMMENT) > -1:
                    # comment already exists, remove it and insert new in case the version changed
                    modifiedFile.pop(headerLineNumber - 1)
                modifiedFile.insert(headerLineNumber, "// " + TOOL_SORTED_LIST_COMMENT + " version " + MODULE_VERSION_MAJOR + "." + MODULE_VERSION_MINOR + "." + MODULE_VERSION_PATCH + "\n")
            
                #delete the original file 
                if os.path.exists(fileToEdit):
                    os.remove(fileToEdit)
                #create a new file with the same name
                temp_file = open(fileToEdit,"w+")    
                for line_num in range(0, len(modifiedFile)):
                    temp_file.write(modifiedFile[line_num])
                temp_file.close()
            
            print("\tprogram ClassBSignatureSort finished")
            break   #exit for loop looping for header
        #else stay in for loop looking for header
        
    if headerFound == False:
        print("\tHeader not found\nprogram CLassBSignatureSort terminated")
        
        
        
        
#----------------------------------------------------------------------------------------------------------------------------
#----------------------------------------------------------------------------------------------------------------------------
# Start of Main
#----------------------------------------------------------------------------------------------------------------------------
#----------------------------------------------------------------------------------------------------------------------------

if __name__ == "__main__":
    print("\nRun " + "ClassBSignatureSort" + " Version {}.{}.{}".format(MODULE_VERSION_MAJOR, MODULE_VERSION_MINOR, MODULE_VERSION_PATCH))

    #get the file to sort from the command prompt
#    print("Enter the file path of the ClassB_Signature.h:")
#    file_to_edit = input()
#    print("File path entered: ",file_to_edit)
#    if os.path.exists(file_to_edit) == False:
#        print("Could not find file " + file_to_edit)
#        print("ClassBSignatureSort terminated")
#    else: 
#        OrderFilesAlphabetically(file_to_edit)
 
    
    #get the file from the arguments
#    if len(sys.argv) <= 1:
#        print("\tFile path must be passed as an argument, program ClassBSignstureSort terminated")
#    elif len(sys.argv) >= 3:
#        print("\tArgument must be a single file path, program ClassBSignstureSort terminated")
#    else:
#        file_to_edit = sys.argv[1]
#        print("\tFile path: " + file_to_edit)
#        if os.path.exists(file_to_edit) == False:
#            print("\tCould not find file " + file_to_edit)
#            print("\tprogram ClassBSignstureSort terminated")
#        else:
#            OrderFilesAlphabetically(file_to_edit)               
            
            
            
    currentWorkingDirectory = os.getcwd()
    print("\tprogram ClassBSignature working directory " + currentWorkingDirectory)
    sourceDirectory = currentWorkingDirectory.lower()
    sourceDirectory = sourceDirectory.replace("/", "\\")
    sourceDirectory = sourceDirectory + "\\source"
    if os.path.exists(sourceDirectory) == False:
        print("\tcount not find " + sourceDirectory)
    else:
        #search the source folder for the ClassB_Signature.h file
        fileDirectory = FindFile("ClassB_Signature.h", sourceDirectory)
        if fileDirectory == "NULL":
            print("\tCould not find file ClassB_Signature.h")
        else:
            print("\tFile Path: " + fileDirectory)
            OrderFilesAlphabetically(fileDirectory)
            
#end main        