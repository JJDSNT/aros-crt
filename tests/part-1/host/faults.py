"""Puts one fault into owner_core.c. MIT licence.  usage: faults.py FILE NUMBER; FILE -: say what it is"""
import sys
U = "        if (users)\n        {\n            place_Lock(op);\n            (*users)--;\n            place_Unlock(op);\n        }\n"
F = {
 1: ("the library's counter goes down before the call", [(U, ""), ("        function(client, OCP_GONE, 0);\n", U + "        function(client, OCP_GONE, 0);\n")]),
 2: ("a client is moved after its call, not before", [("        list_Remove(&client->oc_Node);\n        function = client->oc_Function;\n        if (client", "        function = client->oc_Function;\n        place_Unlock(op);\n        function(client, OCP_END, how);\n        place_Lock(op);\n        list_Remove(&client->oc_Node);\n        if (client"), ("        place_Unlock(op);\n\n        function(client, OCP_END, how);\n", "        place_Unlock(op);\n")]),
 3: ("a release does not see that the end has begun", [("        if (client->oc_State == OCS_ENTERED)\n", "        if (client->oc_State == OCS_ENTERED || client->oc_State == OCS_ENDED)\n")]),
 4: ("an owner that is ending can be joined", [("join->to_State != TOS_OPEN || ", "")]),
 5: ("found without counting", [("            client->oc_Uses++;\n", "")]),
 7: ("a client that was released is still taken for one", [("        if (mine && !(client->oc_Flags & OCF_ENDONLY))\n            list_Remove(&client->oc_All);\n", "")]),
 8: ("the last count goes and nobody is told of the end", [("owner->to_Kind == TOK_HELD && owner->to_Holders == 1", "0 && owner->to_Holders == 1")]),
 9: ("the last count ends an owner of any kind", [("owner->to_Kind == TOK_HELD && owner->to_Holders == 1", "owner->to_Holders == 1")]),
 10: ("a client that may wait can enter a TOK_HELD", [(" && !(owner->to_Kind == TOK_HELD && (client->oc_Flags & OCF_MAYWAIT))", "")]),
 11: ("a TOK_HELD can be joined", [(" || join->to_Kind == TOK_HELD", "")]),
 12: ("the end by the last count does not close the owner first", [("        owner->to_State = TOS_CLOSING;\n        place_Unlock(op);\n        owner_Tell(op, owner, OCH_OWN); ", "        place_Unlock(op);\n        owner_Tell(op, owner, OCH_OWN); ")]),
 6: ("the contexts of a removed task are forgotten", [("        if (!ctx)\n            return;\n\n        owner = ", "        if (!ctx || 1)\n            return;\n\n        owner = ")]),
}
name, n = sys.argv[1], int(sys.argv[2])
if name == "-": print(F[n][0]); sys.exit()
if n:
    s = open(name).read()
    for a, b in F[n][1]:
        assert s.count(a) == 1, a
        s = s.replace(a, b)
    open(name, "w").write(s)
