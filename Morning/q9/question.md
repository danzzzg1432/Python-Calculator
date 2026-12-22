# Question 9 (5 marks)

*Write your answers for this question in **q9.txt**.*

Consider a modification to Insertion Sort which, instead of inserting the next item into the sorted part of the array, inserts the element into an AVL tree and marks that element removed in the array.

Duplicates are handled by inserting normally, and randomly choosing to traverse left or right on any nodes with the same value.

**(a) (1 mark)**

How would you use the final AVL tree to produce a sorted list?

**(b) (2 marks)**

What is the worst-case time complexity of this modified algorithm? **Justify your answer.**

**(c) (2 marks)**

Which of stability, adaptiveness, and in-place, if any, have changed after modification? State what has changed, and explain why.

## Submission

Submit using the following command:

```sh
give q9
```

Read all the output produced by the command. Remember that you can use the `give` command (with no arguments) to check what you have submitted so far.
