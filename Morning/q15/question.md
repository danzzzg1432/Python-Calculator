# Question 15 (5 marks)

*Write your answers for this question in **q15.txt**.*

Consider the following trie:

```
                Root
           /            \
         e                f
       /   \              |
      l      x            i
      |     / \           |
      a    c   i          n
      |    |   |        /   \
      t    i  (t)      a     i
      |    |           |     |
     (e)   t          (l)    s
      |    |           |     |
     (d)  (e)          l    (h)
                       |     |
                      (y)    e
                             |
                            (d)
```

Finishing nodes are indicated by brackets, e.g. `(t)`.

**(a) (2 marks)**

List the words of the trie as they are encountered in a post-order traversal.

**(b) (1 mark)**

How many nodes of the trie would be checked to determine if "exam" is a word in the trie?

**(c) (2 marks)**

How many nodes of the trie would be removed if "finally" was deleted? State which nodes, if any, would be removed.

## Submission

Submit using the following command:

```sh
give q15
```

Read all the output produced by the command. Remember that you can use the `give` command (with no arguments) to check what you have submitted so far.
