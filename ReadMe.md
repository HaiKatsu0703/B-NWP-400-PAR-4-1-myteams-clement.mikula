# Network Norm Teams

## Help
    show help
- client send "help"

## Login
    set the user_name used by client
- client send "login" "$username"

## Logout
    disconnect the client from the server
- client send "logout"

## Users
    get the list of all users that exist on the domain
- client send "users"

## User
    get information about a user
- client send "user" "$uuid"

## Send
    send a message to a user
- client send "send" "$user_uuid" "$message_body"

## Messages
    list all messages exchange with an user
- client send "messages" "$user_uuid"

## Subscribe
    subscribe to the event of a team and its sub directories (enable reception
of all events from a team)
- client send "subscribe" "$team_uuid"

## Subscribed ?
    list all subscribed teams or list all users subscribed to a team
- client send "subscribed ?" "$team_uuid"

## Unsubscribe
    unsubscribe from a team
- client send "unsubscribe" "$team_uuid"

## Use ?
     use specify a context team/channel/thread
- client send "use ?" "$team_uuid" "$channel_uuid"

## Create
    based on what is being used create the sub resource
- client send "create"

## List
    based on what is being used list all the sub resources
- client send "list"

## Info
    based on what is being used list the current
- client send "info"