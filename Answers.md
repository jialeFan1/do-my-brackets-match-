# Assignment 3: Answers

**Complete this document, commit your changes to Github and submit the repository URL to Canvas.** Keep your answers short and precise.

Your Name: Jiale Fan 48299801

[x] Early submission (48 hrs)

[x] Bonus work. Describe: Unbalanced brackets in comments (//, and /*) and character or string definitions (i.e., in single and double quotation marks) do not produce an error. Program also can check \* and *\ and string delimiters " and ' for consistency. 


## Answers
1. How long did the program take with each version (You will need more than the test data)?  Describe what differences in run time you expect for your implementation. What you see in your experiments?

   >  About 0 milliseconds for both version. 

2. Discuss the difference in memory usage based on your implementation. You will need to think about how the versions store data.

   > In general, a stack can be more memory-efficient than a vector for small, fixed-size data structures that don't need to grow or shrink dynamically. However, for larger data structures that need to grow or shrink dynamically, a vector can be more memory-efficient because it can resize itself as needed and avoid the overhead of repeatedly allocating and deallocating memory.

3. Which version would you use in practice. Why?

   > I will use vector for large or multiple file check.

4. Make sure that your stack implementation does not have memory leaks.

   ```
test_data/test.h: OK
Time taken for test_data/test.h: 54 milliseconds
Checking all files took 59 milliseconds
==665== 
==665== HEAP SUMMARY:
==665==     in use at exit: 0 bytes in 0 blocks
==665==   total heap usage: 35 allocs, 35 frees, 82,037 bytes allocated
==665== 
==665== All heap blocks were freed -- no leaks are possible
==665== 
==665== For lists of detected and suppressed errors, rerun with: -s
==665== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)

   ```

5. Did you attempt any bonuses? If so, please give a brief description of what you did.

   > Yes, My program is able to check unbalanced brackets in comments (//, and /*) and character or string definitions (i.e., in single and double quotation marks) do not produce an error. Program also can check \* and *\ and string delimiters " and ' for consistency. 
