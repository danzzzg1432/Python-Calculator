# Question 13 (5 marks)

*Write your answers for this question in **q13.txt**.*

Consider a hash table which uses the hash function $h(k) = (2 \times k)\ \%\ 11$, resolves collisions using linear probing, and utilises tombstone deletion.

The table below is the initial state of the hash table, with `DEL` representing a tombstone.

| **Index** | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| **Key** | | | DEL | | 13 | 2 | | 20 | | | 5 |

Show the state of the hash table after performing each of the following operations, in the order below:

```
insert 9
delete 20
insert 22
insert 27
```

## Submission

Submit using the following command:

```sh
give q13
```

Read all the output produced by the command. Remember that you can use the `give` command (with no arguments) to check what you have submitted so far.
