# Homework 3 - Data Structures and Algorithms

**Name: Ioan George Victor - Grup: 315CA**
**Name: Raducu Ioan Stefan - Grup: 315CA**
**Data Structures and Algorithms - Homework 3 Team:**
* george_victor.ioan
	* Task 1 - Friendship network
	* Task 3 - Social Media
		* feed
		* view-profile
		* friends-repost
* ioan_stefan.raducu
	* Task 2 - Posts
	* Task 3 - Social Media
		* common-group

## Description:
This project simulates how a social media app works. This app is made in three parts:
* Task 1 - Friendship network (is responsable for the connections between users)
* Task 2 - Posts (represents the way that posts/reposts are handled)
* Task 3 - Social Media (combines the previous tasks creating some real-life features)

In this project the main structures used are:
* database structure (it unites all the main structures)
* user graph (a graph representing the connections between users)
* post list (a doubly linked list containing all posts)
* likes hashtables (two hashtables representing which users liked which posts and a like count for each post)

In the making of the mentioned structures we use secondary structures such as:
* linked list
* doubly linked list
* hashtable
* simple graph
* generic tree

## Task 1 - Friendship network

This task represent a social network stored as a unoriented graph.

- `add <name-1> <name-2>`
Add a connection between user named `<name-1>` and `<name-2>` in the social network.

- `remove <name-1> <name-2>`
Remove a connection between user named `<name-1>` and `<name-2>` from the social network.

- `distance <name-1> <name-2>`
Display the distances between 2 friends/users if they are connected. To find the distance a slightly modified bfs algorithm is used. The algorithm find all distance between the first user named `<name-1>` and all of his friends then check if there is a distance the from first user to the second user named `<name-2>` and if it is it display it, otherwise display a mesage saying that there isant a way between them.

- `suggestions <name>`
Display the friends of the friends of the user named `<name>` which aren't already in the user friends list. The program search in the all frineds lists of the user's friends if there are any posible suggestions for the user.

- `common <name-1> <name-2>`
Prints the common friends between the first user named `<name-1>` and the second user named `<name-2>`. The program compare the friends lists of both of them looking for name pairs.

- `friends <name>`
Prints the friends number of user named `<name>`.

- `popular <name>`
Display the user with the most frineds between the user named `<name>` and his firends. The program search for the person with the biggest friends list.

## Task 2 - Posts
This task represents the posts functionality. A post is made of an id that is unique and it increments with each post/repost made, a title, the id of the user that posted it and an events tree, representing the reposts of a user. An repost has the same properties of a post, except that the title and events tree are marked as NULL. There are a couple of commands regarding posts, those being:
* `create <name> <title>`
Creates a post for user `<name>` with the title `<title>`. It inserts it in a doubly linked list containing all posts. Each post is pushed to the back of the list and, given that every time a post is created the id increments, it is mentained sorted by the post id.
* `repost <name> <post-id> [repost-id]`
Creates a repost for a post. It gets the `name` of the user, the `post-id` of the original post and, if provided, `repost-id`, if the new repost is a repost of a repost. If there is no `repost-id` mentioned, the new repost is inserted as a child of the root post and inserted inside the tree otherwise.
* `common-repost <post> <repost-id-1> <repost-id-2>`
This command shows the first common repost of two reposts with the id's `repost-id-1` and `repost-id-2`. Those reposts are inside the post with the id `post`. To find the first common repost, all ancestors of both reposts are pushed back into two separate doubly linked lists. Note that, because reposting to a repost with a smaller id is impossible, the lists are in a decending sorted order by the repost id's. Then, because they are sorted, we can perform a merge to find the first equal id. This is the id of the post/repost we want to print.
* `like <name> <post-id> [repost-id]`
Adds a like to a post/repost with the id `post-id` or `repost-id`, from the user `name`. The like freature acts like a toggle, when the post is already liked by the user, that means that when the user likes it again, it is an unlike. To store the likes we added two hashtables, one that remembers which user liked which post and another that stores how many likes each post has. If we see that the hashtable that stores who liked which post has an entry, that means the user likes the post, otherwise it means that it is an unlike. When a like is registered we increment the post's likes in the like count hashtable, otherwise we decrement.
* `ratio <post-id>`
This prints the repost of the post that has the id `post-id` that has the most likes if that repost is more liked than the post or `The original post is the highest rated` otherwise. To do this we perform a search inside the events tree of the post and store the maximum likes a post has. In the code we passed two arguments inside a `void *`, the first `sizeof(ht_map *)` bytes are the address of the like count hashtable and the next `sizeof(int)` are the id of the maximum post/repost. In this way we return the maximum post inside the `void *` parameter.
* `delete <post-id> [repost-id]`
Deletes the post/repost with the `post-id`, or `repost-id` if provided, and all of its descendents inside the tree.
* `get-likes <post-id> [repost-id]`
Prints how many likes a post/repost with the id of `post-id`/`repost-id` has. It queries the like count hashtable.
* `get-reposts <post> [repost-id]`
Prints all repost of a post/repost with the id of `post`/`repost-id`. This is done using an preorder browsing of the descendents.

## Task 3 - Social Media

This task combines the previous tasks creating some real-life features.

- `feed <name> <feed-size>`
This feature mimick a person named `<name>` first page displaying the latest `<feed-size>` posts of his friends.

- `view-profile <name>`
Display all posts and reposts of an user named `<name>`. This function uses the search function `tr_find_first` that uses a compare function to find the repost of the user of an other post.

- `friends-repost <name> <post-id>`
Display all users that reposted the post with the id `<post-id>` of the user named `<name>`. This program uses two search functions first is the `dll_find_first` and the second is `tr_find_first` both of them working similarly.

* `common-group <name>`
Print an user's clique. A clique is a group of users that have the property of being all friends with all another. We can treat this group as being the largest complete subgraph of the users graph that has the property mentioned before and contains said user. The aproach we have taken in tackling this problem is by using a queue and memoization. The queue is a doubly linked list and we use memoization by storing all of the searched cliques inside a hashtable in string form. The queue starts by storing a clique composed only of the user itself, than it grows by pushing all cliques that can be made by appending a user to the clique stored in the queue's front. A big time improvement was the memoization. Each time a new clique is formed we add it to the group hashtable, and if we encounter that group again we ignore it. This way we never insert a clique twice in the queue. Another improvement we have made is that we used to copy the clique in another doubly linked list before checking that it was a valid clique. That made the Valgrind time higher with all the allocations and frees, it being around 12 seconds on the last test. By inserting the new possible friend inside the same clique and removing afterwards, than check, we only copy when a valid clique is formed. That reduces the Valgrind time from 12 seconds down to 7, which is quite fast for this sort of query. Another reason why we chose this implementation is because the link towards the mathematical proof was not that visible inside the assignment and that made me think of this solution which, to me, seems more intuitive than recursion and stacks.

### Comments about the assignment
This assignment was great for exercising the structures made before, and also the newer ones, the graph and the tree. The tasks are resonable, what we expect from an assignment, except the `common-group` task. The cliques really were more interesting. This homework prioritizes how we use the data structures more than working on memleaks, which is refreshing.