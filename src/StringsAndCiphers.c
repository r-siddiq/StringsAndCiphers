#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "StringsAndCiphers.h"
#include <ctype.h>
#include <string.h>

/***********
 * Strings *
 ***********/

/**
* This function takes in a c-string and returns it's length.  It **does not** use the strlen(...) function in string.h
* @param str The string that we will be finding the length of.  It will be null terminated
* @return The lenght of the inpurt string
*/
int get_str_length(char* str) {
// Note: You cannot use any functions in string.h for this function!
// Question: How do we know that we've gotten to the end of a c-string?
// Answer: It is indicated by the null terminator character '\0'
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

/**
* Returns a pointer to a copy of the original string.  It **does not** use strcpy or any related function (but may use strlen)
* @param str An input string that is null terminated
* @return a new char* that copies the input string str
*/
char* copy_str(char* str) {
// Note: You cannot use any functions in string.h for this function!
    int length = get_str_length(str);
    char *copy = (char*)malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    for (int i = 0; i <= length; ++i) {
        copy[i] = str[i];
    }
    return copy;
}

/**
* Truncates a string to a the given length, not including the null terminator.  If the given length is longer than the original string the original string is returned unchanged.
* @param str A null-terminated input string
* @param new_length The length of the output string.
*/
void truncate_string(char* str, int new_length) {
// Note: You cannot use any functions in string.h for this function!
    if (str == NULL || new_length <= 0) {
        // If the string is null or new length is less than or equal to zero, set the first character to null terminator
        if (str != NULL) {
            str[0] = '\0';
        }
        return;
    }
    // Get the length of the original string
    int length = get_str_length(str);
    // If new_length is greater than the original length, do nothing
    if (new_length >= length) {
        return;
    }
    // Set the character at new_length position to null terminator
    str[new_length] = '\0';
}

/**
* Converts a given string, str, to all uppercase letters
* @param str A null-terminated input string
*/
void to_uppercase(char* str) {
    if (str == NULL) {
        return;
    }
    while (*str != '\0') {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str -32;
        }
        str++;
    }
}

/**
* Converts a given string, str, to all lowercase letters
* @param str A null-terminated input string
*/
void to_lowercase(char* str) {
    if (str == NULL) {
        return;
    }
    while (*str != '\0') {
        if (*str >= 'A' && *str <= 'Z') {
            *str = *str +32;
        }
        str++;
    }
}

/**
* Finds the index of the first usage of a target character, starting from 0.  If it doesn't exist return -1
* @param str A null-terminated input string
* @param target A character to find in string
* @return The index of the first usage of the target character in the string
*/
int find_first_index(char* str, char target) {
// Note: You cannot use any functions in string.h for this function!
    if (str == NULL) {
        printf("Input string is NULL\n");
        return -1;  // Return -1 if the input string is NULL
    }
    int index = 0;
    while (str[index] != '\0') {
        if (str[index] == target) {
            return index;  // Return the index of the first occurrence
        }
        index++;
    }
    return -1;  // Return -1 if the target character is not found
}

/**
* Finds the index of the last usage of a target character, starting from 0.  If it doesn't exist return -1
* @param str A null-terminated input string
* @param target A character to find in string
* @return The index of the last usage of the target character in the string
*/
int find_last_index(char* str, char target) {
// Note: You cannot use any functions in string.h for this function!
    if (str == NULL) {
        printf("Input string is NULL\n");
        return -1;  // Return -1 if the input string is NULL
    }
    int lastIndex = -1;
    int index = 0;
    char lowerTarget = tolower(target);
    while (str[index] != '\0') {
        if (tolower(str[index]) == lowerTarget) {
            lastIndex = index;  // Update lastIndex to the current index
        }
        index++;
    }
    return lastIndex;  // Return the last index of the occurrence
}

/**************
 * Structures *
 **************/
/**
* Create a new person object and return the object
* @param first_name The first name of the new person as a null-terminated string
* @param last_name The last name of the new person as a null-terminated string
* @param age The age of the person as an int
* @return A Person struct containing the new person
*/
Person person_make_new(char* first_name, char* last_name, int age) {
    Person new_person;
    // Copy the first name
    char* first_name_copy = copy_str(first_name);
    int first_name_length = get_str_length(first_name_copy);
    for (int i = 0; i < first_name_length; ++i) {
        new_person.first_name[i] = first_name_copy[i];
    }
    new_person.first_name[first_name_length] = '\0';
    free(first_name_copy);
    // Copy the last name
    char* last_name_copy = copy_str(last_name);
    int last_name_length = get_str_length(last_name_copy);
    for (int i = 0; i < last_name_length; ++i) {
        new_person.last_name[i] = last_name_copy[i];
    }
    new_person.last_name[last_name_length] = '\0';
    free(last_name_copy);
    // Set the age
    new_person.age = age;
    return new_person;
}

/**
 * Return a string containing the full name and age of the person in the format "First Last (age)"
 * @param person The person to get the relevant string for
 * @return A string containing the name of the person
 */
char* person_to_string(Person person) {
    // Allocate memory for the resulting string
    // Assuming the maximum size required
    int max_length = 50 + 50 + 3; // first name + last name + " ()" + age digits
    char* result = (char*)malloc(max_length);
    if (result == NULL) {
        return NULL; // Return NULL if memory allocation fails
    }
    // Format the string using sprintf
    sprintf(result, "%s %s (%d)", person.first_name, person.last_name, person.age);

    return result;
}

/**
* A function to create a new empty group
* @param group_name A null-terminuated string to name the new group
* @return A new Group struct
*/
Group group_make_new(char* group_name) {
    Group new_group;
    new_group.group_name = copy_str(group_name);
    new_group.num_members = 0; // Initialize num_members to 0
    for (int i = 0; i < GROUP_MAX_SIZE; ++i) {
        new_group.group_members[i] = NULL;
    }
    return new_group;
}

/**
* A function to find the total number of people in the group
* @param group A Group struct that contains some number of people
* @return The number of users in the group
*/
int num_people_in_group(Group group) {
    return group.num_members; // Return the value of num_members
}

/**
* Get the number of free spaces remaining in the group
* @param group A Group struct that contains some number of people
* @return The number of free spaces in the group
*/
int free_spaces_in_group(Group group) {
    return GROUP_MAX_SIZE - group.num_members; // Calculate free spaces
}

/**
* Add a person to the group if possible and return the total number of free space in the group. Otherwise return -1.
* @param group A group struct that contains some number of people
* @param person_to_add The person to add to the group
* @return The number of free spaces after add the new person, -1 if the group was already full
*/
int add_person(Group* group, Person* person_to_add) {
// Question: Say we have already added a person to the group and try to add them again.  What should be we do?  Where can we check what the expected behavior is?
// Answer: We return -1 if there is an attempt to re-add a person
// Check if num_members is NULL to handle uninitialized groups
    if (group->num_members >= GROUP_MAX_SIZE) {
        return -1;  // Return -1 if the group is full
    }
    for (int i = 0; i < group->num_members; ++i) {
        if (group->group_members[i] == person_to_add) {
            return -1;  // Return -1 if the person is already in the group
        }
    }
    group->group_members[group->num_members] = person_to_add;  // Add person to group
    group->num_members++;  // Increment num_members
    return GROUP_MAX_SIZE - group->num_members;  // Return number of free spaces
}

/**
* Remove a person from the group if they are in the group, otherwise return -1
* @param group A Group struct that contains some number of people
* @param person_to_remove A person to remove from the group
* @return The number of people remaining in the group, -1 if the person was not in the group
*/
int remove_person(Group* group, Person* person_to_remove) {
    int index = -1;
    for (int i = 0; i < group->num_members; ++i) {
        if (group->group_members[i] == person_to_remove) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return -1;  // Return -1 if the person is not found in the group
    }
    for (int i = index; i < group->num_members - 1; ++i) {
        group->group_members[i] = group->group_members[i + 1];
    }
    group->group_members[group->num_members - 1] = NULL;
    group->num_members--;  // Decrement num_members
    return group->num_members;  // Return number of remaining people in the group
}

/*
* Caesar Cipher
*/
/**
* Shift a character 'left' by the shift amount by subtracting the shift size.
*  e.g. 'a' with a shift_size = 1 will become 'z'
* @param input_char
* @param shift_size
* @return
*/
char shift_left(char input_char, int shift_size) {
    if (isalpha(input_char)) {
        char base = 'a';  // Always use lowercase base
        char lower_char = tolower(input_char);
        return base + (lower_char - base - shift_size + 26) % 26;
    }
    return input_char;
}

/**
* Shift a character 'right' by the shift amount by subtracting the shift size.
*  e.g. 'z' with a shift_size = 1 will become 'a'
* @param input_char
* @param shift_size
* @return
*/
char shift_right(char input_char, int shift_size) {
    if (isalpha(input_char)) {
        char base = 'a';  // Always use lowercase base
        char lower_char = tolower(input_char);
        return base + (lower_char - base + shift_size) % 26;
    }
    return input_char;
}

/**
* Encrypts a string using a given shift.  Note: All characters should be converted to lowercase
* @param input_str
* @param shift_size
* @return
*/
char* encrypt_caesar(char* input_str, int shift_size) {
    int length = get_str_length(input_str);
    char* encrypted_str = (char*)malloc((length + 1) * sizeof(char));
    if (encrypted_str == NULL) {
        return NULL;
    }
    for (int i = 0; i < length; ++i) {
        char original_char = tolower(input_str[i]);
        if (original_char >= 'a' && original_char <= 'z') {
            encrypted_str[i] = 'a' + (original_char - 'a' - shift_size + 26) % 26;
        } else {
            encrypted_str[i] = original_char;
        }
    }
    encrypted_str[length] = '\0';
    return encrypted_str;
}

/**
* Decrypts a string using a given shift.  Note: All characters should be converted to lowercase
* @param input_str
* @param shift_size
* @return
*/
char* decrypt_caesar(char* input_str, int shift_size) {
    int length = get_str_length(input_str);
    char* decrypted_str = (char*)malloc((length + 1) * sizeof(char));
    if (decrypted_str == NULL) {
        return NULL;
    }
    for (int i = 0; i < length; ++i) {
        char original_char = input_str[i];
        if (isalpha(original_char)) {
            char base = islower(original_char) ? 'a' : 'A';
            decrypted_str[i] = base + (tolower(original_char) - base + shift_size) % 26;
        } else {
            decrypted_str[i] = original_char;
        }
    }
    decrypted_str[length] = '\0';
    return decrypted_str;
}

/*
* General substitution Cipher
*/

/**
* Returns true if a given encryption key has a valid decryption key.
* @param encryption_key
* @return
*/
bool is_reversible(int *encryption_key) {
    if (encryption_key == NULL) return false;
    int seen[26] = {0};
    for (int i = 0; i < 26; ++i) {
        int v = encryption_key[i];
        if (v < 0 || v >= 26) return false;  // out of range
        if (seen[v]) return false;           // duplicate -> not a bijection
        seen[v] = 1;
    }
    return true;
}

/**
* Generates a decryption key based on the encryption key, if one exists.  Otherwise returns NULL
* @param encryption_key
* @return
*/
int* get_decryption_key(int *encryption_key) {
    if (!is_reversible(encryption_key)) {
        return NULL;
    }
    int *decryption_key = (int*) malloc(26 * sizeof(int));
    if (!decryption_key) return NULL;

    // encryption_key maps plaintext index p -> ciphertext index c
    // decryption_key must map ciphertext index c -> plaintext index p
    for (int p = 0; p < 26; ++p) {
        int c = encryption_key[p];
        decryption_key[c] = p;
    }
    return decryption_key;
}

/**
* Takes the input string and the encryption key and encrypts the input string in place
* @param input_str
* @param encryption_key
*/
void encrypt_substitution(char* input_str, int* encryption_key) {
    // Encrypt each character in the input string
    for (int i = 0; input_str[i] != '\0'; ++i) {
        char current_char = input_str[i];
        if (current_char >= 'a' && current_char <= 'z') {
            input_str[i] = 'a' + encryption_key[current_char - 'a'];
        } else if (current_char >= 'A' && current_char <= 'Z') {
            input_str[i] = 'A' + encryption_key[current_char - 'A'];
        }
    }
}

/**
* Takes an encrypted input string and a decryption key and decrypts a string in place
* @param input_str
* @param decryption_key
*/
void decrypt_substitution(char* input_str, int* decryption_key) {
    for (int i = 0; input_str[i] != '\0'; ++i) {
        char current_char = input_str[i];
        if (current_char >= 'a' && current_char <= 'z') {
            input_str[i] = 'a' + decryption_key[current_char - 'a'];
        } else if (current_char >= 'A' && current_char <= 'Z') {
            input_str[i] = 'A' + decryption_key[current_char - 'A'];
        }
    }
}